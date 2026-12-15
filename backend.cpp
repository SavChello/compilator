#include "parse.h"
//#define F_DEBUG

int initCPU(CPU* cpu, char* text_buffer) 
{
    assert(cpu);

    #ifdef FLAG_DEBUG
    FILE* file = fopen(FILE_OUT, "w");
    fclose(file);
    #endif

    char* buffer;
    size_t count_chars = readFile(text_buffer, &buffer);
    memset(cpu->labels, 0, sizeof(cpu->labels));
    cpu->labels_cnt = 0;
    cpu->byte_cod = (stackElem_t*)calloc(1, (countEnters(buffer, count_chars)) * sizeof(stackElem_t) * 2);
    memset(cpu->RAM, 0, sizeof(cpu->RAM));
    if (!cpu->byte_cod) return 0;

    cpu->count_elems = cutIndexAsm(cpu, buffer, count_chars);
    STACK_INIT(cpu->stk, count_elem_stk);
    STACK_INIT(cpu->reverse_go, count_labels);
    cpu->regs.ax = 0;
    cpu->regs.bx = 0;
    cpu->regs.cx = 0;
    cpu->regs.dx = 0;
    cpu->regs.bp = 0;

    free(buffer);
    assert(cpu);
    return 0;
}

void destructCPU(CPU* cpu) 
{
    // assert_cpu(cpu);
    // FIXME: assert_cpu and then if(cpu == NULL) { ... }
    // I think assert can be removed
    if (cpu == NULL) return;

    stackDestruct(&(cpu->stk));
    stackDestruct(&(cpu->reverse_go));
    if (cpu->byte_cod != NULL) {
        free(cpu->byte_cod);
        cpu->byte_cod = NULL;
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



int labelToAdr(CPU* cpu) 
{
    assert(cpu);
    int i = -1;
    int label_num = 0;
    while(++i < cpu->count_elems) {
        switch ((int)(cpu->byte_cod[i])) {
            case ASM_JA:
            case ASM_JAE:
            case ASM_JB:
            case ASM_JBE:
            case ASM_JE:
            case ASM_JNE:
            case ASM_CALL:
            case ASM_JMP:
                label_num = (int)cpu->byte_cod[i + 1];
                cpu->byte_cod[i + 1] = cpu->labels[label_num];
                i++;
                break;
            case ASM_PUSH:
            case ASM_POP:
            case ASM_PUSHr:
            case ASM_POPm:
            case ASM_PUSHm:
                i++;
                break;
        }
    }
    return 0;
}

int byteCode(CPU* cpu) 
{
    assert(cpu);
    int i = 0;
    labelToAdr(cpu);

    do {
        #ifdef FLAG_DEBUG
        cpDump(cpu, i);
        #endif

        switch ((int)(cpu->byte_cod[i])) 
        {
            case ASM_PUSH:   doPUSH(cpu, &i);  break;
            case ASM_ADD:    doADD(cpu);       break;
            case ASM_SUB:    doSUB(cpu);       break;
            case ASM_DIV:    doDIV(cpu);       break;
            case ASM_SQRT:   doSQRT(cpu);      break;
            case ASM_OUT:    doOUT(cpu);       break;
            case ASM_POP:    doPOP(cpu, &i);   break;
            case ASM_PUSHr:  doPUSHr(cpu, &i); break;
            case ASM_PUSHm:  doPUSHm(cpu, &i); break;
            case ASM_POPm:   doPOPm(cpu, &i);  break;
            case ASM_MUT:    doMUT(cpu);       break;
            case ASM_MOD:    doMOD(cpu);       break;
            case ASM_JMP:    doJMP(cpu, &i);   break;
            case ASM_JA:     doJA(cpu, &i);    break;
            case ASM_JAE:    doJAE(cpu, &i);   break;
            case ASM_JB:     doJB(cpu, &i);    break;
            case ASM_JBE:    doJBE(cpu, &i);   break;
            case ASM_JE:     doJE(cpu, &i);    break;
            case ASM_JNE:    doJNE(cpu, &i);   break;
            case ASM_IN:     doIN(cpu);        break;
            case ASM_CALL:   doCALL(cpu, &i);  break;
            case ASM_RET:    doRET(cpu, &i);   break;
            case ASM_HLT:    return 1;
        }
    } while (++i < cpu->count_elems);
    return 0;
}

void doPUSH(CPU* cpu, int* i)
{
    stackPush(&cpu->stk, cpu->byte_cod[++(*i)]);
}

void doADD(CPU* cpu)
{   
    stackElem_t elem1 = stackPop(&cpu->stk);
    stackElem_t elem2 = stackPop(&cpu->stk);
    stackPush(&cpu->stk, elem1 + elem2);
}

void doSUB(CPU* cpu) 
{
    stackElem_t elem1 = stackPop(&cpu->stk);
    stackElem_t elem2 = stackPop(&cpu->stk);
    stackPush(&cpu->stk, elem2 - elem1);
} 

void doDIV(CPU* cpu)
{
    stackElem_t elem1 = stackPop(&cpu->stk);
    stackElem_t elem2 = stackPop(&cpu->stk);
    stackPush(&cpu->stk, elem2 / elem1);
}

void doOUT(CPU* cpu)
{
    printf(RED "[%0.0lf]\n" DEFAULT, stackPop(&cpu->stk));
}

void doPOP(CPU* cpu, int* i)
{
    switch ((int)cpu->byte_cod[++(*i)]) 
    {
        case 1: cpu->regs.ax = stackPop(&cpu->stk); break;
        case 2: cpu->regs.bx = stackPop(&cpu->stk); break;
        case 3: cpu->regs.cx = stackPop(&cpu->stk); break;
        case 4: cpu->regs.dx = stackPop(&cpu->stk); break;
        case 5: cpu->regs.bp = stackPop(&cpu->stk); break;
    }
}

void doPUSHr(CPU* cpu, int* i)
{
    switch ((int)cpu->byte_cod[++(*i)]) 
    {
        case 1: stackPush(&cpu->stk, cpu->regs.ax); break;
        case 2: stackPush(&cpu->stk, cpu->regs.bx); break;
        case 3: stackPush(&cpu->stk, cpu->regs.cx); break;
        case 4: stackPush(&cpu->stk, cpu->regs.dx); break;
        case 5: stackPush(&cpu->stk, cpu->regs.bp); break;
    }
}

void doMUT(CPU* cpu)
{
    stackElem_t elem1 = stackPop(&cpu->stk);
    stackElem_t elem2 = stackPop(&cpu->stk);
    stackPush(&cpu->stk, elem1 * elem2);
}

void doJMP(CPU* cpu, int* i)
{
    *i = (int)cpu->byte_cod[*i + 1] - 1;
}

void doJA(CPU* cpu, int* i)
{
    stackElem_t elem1 = stackPop(&cpu->stk);
    stackElem_t elem2 = stackPop(&cpu->stk);
    if (elem2 > elem1) *i = (int)cpu->byte_cod[*i + 1] - 1;
    else (*i)++;
}

void doJAE(CPU* cpu, int* i)
{
    stackElem_t elem1 = stackPop(&cpu->stk);
    stackElem_t elem2 = stackPop(&cpu->stk);
    if (elem2 >= elem1) *i = (int)cpu->byte_cod[*i + 1] - 1;
    else (*i)++;
}

void doJB(CPU* cpu, int* i)
{
    stackElem_t elem1 = stackPop(&cpu->stk);
    stackElem_t elem2 = stackPop(&cpu->stk);
    if (elem2 < elem1) *i = (int)cpu->byte_cod[*i + 1] - 1;
    else (*i)++;
}

void doJBE(CPU* cpu, int* i)
{
    stackElem_t elem1 = stackPop(&cpu->stk);
    stackElem_t elem2 = stackPop(&cpu->stk);
    if (elem2 <= elem1) *i = (int)cpu->byte_cod[*i + 1] - 1;
    else (*i)++;
}

void doJE(CPU* cpu, int* i)
{
    stackElem_t elem1 = stackPop(&cpu->stk);
    stackElem_t elem2 = stackPop(&cpu->stk);
    if (fabs(elem2 - elem1) < eps) *i = (int)cpu->byte_cod[*i + 1] - 1;
    else (*i)++;
}

void doJNE(CPU* cpu, int* i)
{
    stackElem_t elem1 = stackPop(&cpu->stk);
    stackElem_t elem2 = stackPop(&cpu->stk);
    if (fabs(elem2 - elem1) >= eps) *i = (int)cpu->byte_cod[*i + 1] - 1;
    else (*i)++;
}

void doIN(CPU* cpu)
{
    stackElem_t elem = 0;
    printf("Type for command [IN]: ");
    scanf("%lf", &elem);
    printf("\n");
    stackPush(&cpu->stk, elem);
}

void doCALL(CPU* cpu, int* i)
{
    stackPush(&cpu->reverse_go, *i);
    *i = (int)cpu->byte_cod[*i + 1] - 1;
}

void doRET(CPU* cpu, int* i)
{
    *i = stackPop(&cpu->reverse_go) + 1;
}

void doPUSHm(CPU* cpu, int* i)
{
    switch ((int)cpu->byte_cod[++(*i)]) 
    {
        case 1: stackPush(&cpu->stk, cpu->RAM[(int)cpu->regs.ax]); break;
        case 2: stackPush(&cpu->stk, cpu->RAM[(int)cpu->regs.bx]); break;
        case 3: stackPush(&cpu->stk, cpu->RAM[(int)cpu->regs.cx]); break;
        case 4: stackPush(&cpu->stk, cpu->RAM[(int)cpu->regs.dx]); break;
    }
}
void doPOPm(CPU* cpu, int* i)
{   
    switch ((int)cpu->byte_cod[++(*i)]) {
        case 1: cpu->RAM[(int)cpu->regs.ax] = stackPop(&cpu->stk); break;
        case 2: cpu->RAM[(int)cpu->regs.bx] = stackPop(&cpu->stk); break;
        case 3: cpu->RAM[(int)cpu->regs.cx] = stackPop(&cpu->stk); break;
        case 4: cpu->RAM[(int)cpu->regs.dx] = stackPop(&cpu->stk); break;
    }
}
void doMOD(CPU* cpu)
{
    stackElem_t elem1 = stackPop(&cpu->stk);
    stackElem_t elem2 = stackPop(&cpu->stk);
    stackPush(&cpu->stk, fmod(elem2, elem1));
}
void doSQRT(CPU* cpu)
{
    stackElem_t elem = stackPop(&cpu->stk);
    stackPush(&cpu->stk, sqrt(elem));
}


int cpDump(CPU* cpu, int num) 
{
    FILE* file = fopen(file_dump, "a");
    fprintf(file, "void Dump (CPU* cpu) {\n");
    fprintf(file, " [Ax] = %lg\n", cpu->regs.ax);
    fprintf(file, " [Bx] = %lg\n", cpu->regs.bx);
    fprintf(file, " [Cx] = %lg\n", cpu->regs.cx);
    fprintf(file, " [Dx] = %lg\n", cpu->regs.dx);
    fprintf(file, " [Bp] = %lg\n", cpu->regs.bp);

    fprintf(file, "\nlabels:\n");
    for (int i = 0; i < max_labels; i++) fprintf(file, "[%2.0d]", i);

    fprintf(file, "\n");
    for (int i = 0; i < max_labels; i++) fprintf(file, "[%2.d]", cpu->labels[i]);

    fprintf(file, "\nbyteCode:\n[NUMs]:");
    for (int i = 0; i < cpu->count_elems; i++) fprintf(file, "[%3.d]", i);

    fprintf(file, "\n[VALs]:");
    for (int i = 0; i < cpu->count_elems; i++) fprintf(file, "[%3.lf]", cpu->byte_cod[i]);

    fprintf(file, "\n");
    for (int i = 0; i < num * 5 + 7; i++) fprintf(file, " ");

    fprintf(file, " /|\\\n\n stk {\n");
    for (int i = 0; i < cpu->stk.size; i++) fprintf(file, "\t\t*[%d] = %lg\n", i, cpu->stk.info[i]);
    fprintf(file, "\t}\n}\n");

    fclose(file);
    return 0;
}



int cutIndexAsm(CPU* cpu, char* buffer, size_t count_chars) 
{
	assert(buffer);
    assert(cpu);
    char* start_line = buffer;
    int count = 0;
    for (size_t i = 0; i < count_chars; i++) 
    {
        if (buffer[i] == '\r')
            buffer[i] = '\0';

        if (buffer[i] == '\n') {
            buffer[i] = '\0';
            if (*start_line != '\0')
                asmToByte(start_line, cpu, &count);

            start_line = &buffer[i + 1];
        }
    }
    cpu->byte_cod -= count;
    return count;
}

void redirectInt(double num, CPU* cpu, int* count)
{
    *(cpu->byte_cod) = num; 
    (cpu->byte_cod)++; 
    (*count)++;
}

void redirectAdr(AsmFuncs num, CPU* cpu, int* count)
{
    *(cpu->byte_cod) = num; 
    (cpu->byte_cod)++; 
    (*count)++;
}

void redirectReg(char* arg, CPU* cpu, int* count)
{
    if      (strcmp(arg, "AX") == 0) *(cpu->byte_cod) = REG_AX;
    else if (strcmp(arg, "BX") == 0) *(cpu->byte_cod) = REG_BX;
    else if (strcmp(arg, "CX") == 0) *(cpu->byte_cod) = REG_CX;
    else if (strcmp(arg, "DX") == 0) *(cpu->byte_cod) = REG_DX;

    (cpu->byte_cod)++; 
    (*count)++;
    
}

int asmToByte(char* str_code, CPU* cpu, int* count) 
{
    assert(cpu);
    #ifdef FLAG_DEBUG
    printf("[%d] - [%s]\n", *count, str_code);
    #endif

    char cmd[32] = {0};
    char arg[32] = {0};
    double num = 0;

    if (sscanf(str_code, "%31s %31s", cmd, arg) <= 0) return 0;

    if (cmd[0] == ':') 
    {
        sscanf(cmd, ":%lf", &num);
        cpu->labels[(int)num] = *count;
        return 0;
    }

    AsmFuncs func = asmFuncRet(cmd);
    if (func == ASM_PUSH) 
    {
        if (isalpha(arg[0])) 
        {
            redirectAdr(ASM_PUSHr, cpu, count);
            redirectReg(arg, cpu, count);
        }
        else 
        {
            redirectAdr(ASM_PUSH, cpu, count);
            sscanf(arg, "%lf", &num);
            redirectInt(num, cpu, count);
        }
    }

    else if (func == ASM_POP || func == ASM_PUSHm || func == ASM_POPm) 
    {
        redirectAdr(asmFuncRet(cmd), cpu, count);
        redirectReg(arg, cpu, count);
    }
    else if (func == ASM_JMP || func == ASM_JAE || func == ASM_JBE || func == ASM_JNE || 
             func == ASM_JA  || func == ASM_JB  || func == ASM_JE  || func == ASM_CALL)
    {
        redirectAdr(func, cpu, count);
        sscanf(arg, ":%lf", &num);
        redirectInt(num, cpu, count);
    }
    else 
        redirectAdr(func, cpu, count);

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


int getLabelIndex(CPU* cpu, const char* name)
{
    for (size_t i = 0; i < cpu->labels_cnt; i++)
    {
        if (strcmp(cpu->labels[i].name, name) == 0)
            return i;
    }
    if (cpu->labels_cnt >= max_labels) assert(0);
    if (cpu->labels_cnt < max_labels)    
        labels[labels_cnt].name = strdup(var);
    
    ram->size++;
    return ram->size - 1;
}


