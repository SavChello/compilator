#include "compilator.h"
//#define F_DEBUG

ssize_t readFile(char* filename, char** buffer) {
	// FIXME: assert
    FILE* file = fopen(filename, "rb");
    if (file == NULL)
        return -1; 

    struct stat file_info;
    fstat(fileno(file), &file_info);

    *buffer = (char *)malloc((size_t)(file_info.st_size) + 1);
    size_t count_elems = fread(*buffer, 1, (size_t)(file_info.st_size), file);
    (*buffer)[count_elems] = '\0';
    fclose(file);

    return count_elems;
}

int initSPU(SPU* spu, char* text_buffer) 
{
    assert(spu);

    #ifdef FLAG_DEBUG
    FILE* file = fopen(file_dump, "w");
    fclose(file);
    #endif

    char* buffer;
    size_t count_chars = readFile(text_buffer, &buffer);
    memset(spu->labels, 0, sizeof(spu->labels));
    spu->labels_cnt = 0;
    spu->byte_cod = (stackElem_t*)calloc(1, (countEnters(buffer, count_chars)) * sizeof(stackElem_t) * 2);
    memset(spu->RAM, 0, sizeof(spu->RAM));
    if (!spu->byte_cod) return 0;

    spu->count_elems = cutIndexAsm(spu, buffer, count_chars);
    STACK_INIT(spu->stk, COUNT_ELEM_STK);
    STACK_INIT(spu->reverse_go, COUNT_LABELS);
    spu->regs.ax = 0;
    spu->regs.bx = 0;
    spu->regs.cx = 0;
    spu->regs.dx = 0;
    spu->regs.bp = 0;

    free(buffer);
    assert(spu);
    return 0;
}

void destructSPU(SPU* spu) 
{
    // assert_spu(spu);
    // FIXME: assert_spu and then if(spu == NULL) { ... }
    // I think assert can be removed
    if (spu == NULL) return;

    stackDestruct(&(spu->stk));
    stackDestruct(&(spu->reverse_go));
    if (spu->byte_cod != NULL) {
        free(spu->byte_cod);
        spu->byte_cod = NULL;
    }
}

int countEnters(char* buffer, size_t count_chars) 
{
    int count_strs = 0;

    for (size_t i = 0; i < count_chars; i++) 
    {
        if (buffer[i] == '\n')
            count_strs++;
    }
    return count_strs * 2;
}


int cutIndexAsm(SPU* spu, char* buffer, size_t count_chars) 
{
	assert(buffer);
    assert(spu);
    char* start_line = buffer;
    int count = 0;
    for (size_t i = 0; i < count_chars; i++) 
    {
        if (buffer[i] == '\r')
            buffer[i] = '\0';

        if (buffer[i] == '\n') {
            buffer[i] = '\0';
            if (*start_line != '\0')
                asmToByte(start_line, spu, &count);

            start_line = &buffer[i + 1];
        }
    }
    spu->byte_cod -= count;
    return count;
}

void redirectInt(double num, SPU* spu, int* count)
{
    *(spu->byte_cod) = num; 
    (spu->byte_cod)++; 
    (*count)++;
}

void redirectAdr(AsmFuncs num, SPU* spu, int* count)
{
    *(spu->byte_cod) = num; 
    (spu->byte_cod)++; 
    (*count)++;
}

void redirectReg(char* arg, SPU* spu, int* count)
{
    if      (strcmp(arg, "AX") == 0) *(spu->byte_cod) = REG_AX;
    else if (strcmp(arg, "BX") == 0) *(spu->byte_cod) = REG_BX;
    else if (strcmp(arg, "CX") == 0) *(spu->byte_cod) = REG_CX;
    else if (strcmp(arg, "DX") == 0) *(spu->byte_cod) = REG_DX;
    else if (strcmp(arg, "BP") == 0) *(spu->byte_cod) = REG_BP;

    (spu->byte_cod)++; 
    (*count)++;
    
}

int asmToByte(char* str_code, SPU* spu, int* count) 
{
    assert(spu);
    //#ifdef FLAG_DEBUG
    //printf("[%d] - [%s]\n", *count, str_code);
    //#endif

    char cmd[32] = {0};
    char arg[32] = {0};
    double num = 0;

    if (sscanf(str_code, "%31s %31s", cmd, arg) <= 0) return 0;

    if (cmd[0] == ':') 
    {
        num = getLabelIndex(spu, cmd + 1);
        spu->labels[(int)num].addr = *count;
        return 0;
    }

    AsmFuncs func = asmFuncRet(cmd);
    if (func == ASM_PUSH) 
    {
        if (isalpha(arg[0])) 
        {
            redirectAdr(ASM_PUSHr, spu, count);
            redirectReg(arg, spu, count);
        }
        else 
        {
            redirectAdr(ASM_PUSH, spu, count);
            sscanf(arg, "%lf", &num);
            redirectInt(num, spu, count);
        }
    }

    else if (func == ASM_POP || func == ASM_PUSHm || func == ASM_POPm) 
    {
        redirectAdr(asmFuncRet(cmd), spu, count);
        redirectReg(arg, spu, count);
    }
    else if (func == ASM_JMP || func == ASM_JAE || func == ASM_JBE || func == ASM_JNE || 
             func == ASM_JA  || func == ASM_JB  || func == ASM_JE  || func == ASM_CALL)
    {
        redirectAdr(func, spu, count);
        if (arg[0] == ':') num = getLabelIndex(spu, arg + 1);
        redirectInt(num, spu, count);
    }
    else 
        redirectAdr(func, spu, count);

    return 0;
}


AsmFuncs asmFuncRet(const char* func)
{
    for (int i = 0; asmtable[i].op != ASM_UNKNOWN; i++)
    {
        if (strcmp(func, asmtable[i].text) == 0)
            return asmtable[i].op;
    }
    return ASM_UNKNOWN;
}


int getLabelIndex(SPU* spu, const char* name)
{
    for (size_t i = 0; i < spu->labels_cnt; i++)
    {
        if (strcmp(spu->labels[i].name, name) == 0)
            return i;
    }
    if (spu->labels_cnt >= MAX_LABELS) assert(0);
    if (spu->labels_cnt < MAX_LABELS)    
        spu->labels[spu->labels_cnt].name = strdup(name);
    spu->labels[spu->labels_cnt].addr = -1;

    
    spu->labels_cnt++;
    return spu->labels_cnt - 1;
}
