#include "compilator.h"
//#define FLAG_DEBUG


int labelToAdr(SPU* spu) 
{
    assert(spu);
    int i = -1;
    int label_num = 0;
    while(++i < spu->count_elems) {
        switch ((int)(spu->byte_cod[i])) {
            case ASM_JA:
            case ASM_JAE:
            case ASM_JB:
            case ASM_JBE:
            case ASM_JE:
            case ASM_JNE:
            case ASM_CALL:
            case ASM_JMP:
                label_num = (int)spu->byte_cod[i + 1];
                assert(spu->labels[label_num].addr != -1);
                spu->byte_cod[i + 1] = spu->labels[label_num].addr;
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

int byteCode(SPU* spu) 
{
    assert(spu);
    int i = 0;
    labelToAdr(spu);

    do {
        #ifdef FLAG_DEBUG
        cpDump(spu, i);
        #endif

        switch ((int)(spu->byte_cod[i])) 
        {
            case ASM_PUSH:   doPUSH(spu, &i);  break;
            case ASM_ADD:    doADD(spu);       break;
            case ASM_SUB:    doSUB(spu);       break;
            case ASM_DIV:    doDIV(spu);       break;
            case ASM_DEG:    doDEG(spu);       break;
            case ASM_SQRT:   doSQRT(spu);      break;
            case ASM_SIN:    doSIN(spu);       break;
            case ASM_COS:    doCOS(spu);       break;
            case ASM_TG:     doTG(spu);        break;
            case ASM_CTG:    doCTG(spu);       break;
            case ASM_SH:     doSH(spu);        break;
            case ASM_CH:     doCH(spu);        break;
            case ASM_OUT:    doOUT(spu);       break;
            case ASM_POP:    doPOP(spu, &i);   break;
            case ASM_PUSHr:  doPUSHr(spu, &i); break;
            case ASM_PUSHm:  doPUSHm(spu, &i); break;
            case ASM_POPm:   doPOPm(spu, &i);  break;
            case ASM_MUT:    doMUT(spu);       break;
            case ASM_MOD:    doMOD(spu);       break;
            case ASM_JMP:    doJMP(spu, &i);   break;
            case ASM_JA:     doJA(spu, &i);    break;
            case ASM_JAE:    doJAE(spu, &i);   break;
            case ASM_JB:     doJB(spu, &i);    break;
            case ASM_JBE:    doJBE(spu, &i);   break;
            case ASM_JE:     doJE(spu, &i);    break;
            case ASM_JNE:    doJNE(spu, &i);   break;
            case ASM_IN:     doIN(spu);        break;
            case ASM_CALL:   doCALL(spu, &i);  break;
            case ASM_RET:    doRET(spu, &i);   break;
            case ASM_HLT:    return 1;
        }
    } while (++i < spu->count_elems);
    return 0;
}

void doPUSH(SPU* spu, int* i)
{
    stackPush(&spu->stk, spu->byte_cod[++(*i)]);
}

void doADD(SPU* spu)
{   
    stackElem_t elem1 = stackPop(&spu->stk);
    stackElem_t elem2 = stackPop(&spu->stk);
    stackPush(&spu->stk, elem1 + elem2);
}

void doSUB(SPU* spu) 
{
    stackElem_t elem1 = stackPop(&spu->stk);
    stackElem_t elem2 = stackPop(&spu->stk);
    stackPush(&spu->stk, elem2 - elem1);
} 

void doDIV(SPU* spu)
{
    stackElem_t elem1 = stackPop(&spu->stk);
    stackElem_t elem2 = stackPop(&spu->stk);
    stackPush(&spu->stk, elem2 / elem1);
}
void doDEG(SPU* spu)
{
    stackElem_t elem1 = stackPop(&spu->stk);
    stackElem_t elem2 = stackPop(&spu->stk);
    stackPush(&spu->stk, pow(elem2, elem1));
}


void doOUT(SPU* spu)
{
    printf(RED "[%lg]\n" DEFAULT, stackPop(&spu->stk));
}

void doPOP(SPU* spu, int* i)
{
    switch ((int)spu->byte_cod[++(*i)]) 
    {
        case 1: spu->regs.ax = stackPop(&spu->stk); break;
        case 2: spu->regs.bx = stackPop(&spu->stk); break;
        case 3: spu->regs.cx = stackPop(&spu->stk); break;
        case 4: spu->regs.dx = stackPop(&spu->stk); break;
        case 5: spu->regs.bp = stackPop(&spu->stk); break;
    }
}

void doPUSHr(SPU* spu, int* i)
{
    switch ((int)spu->byte_cod[++(*i)]) 
    {
        case 1: stackPush(&spu->stk, spu->regs.ax); break;
        case 2: stackPush(&spu->stk, spu->regs.bx); break;
        case 3: stackPush(&spu->stk, spu->regs.cx); break;
        case 4: stackPush(&spu->stk, spu->regs.dx); break;
        case 5: stackPush(&spu->stk, spu->regs.bp); break;
    }
}

void doMUT(SPU* spu)
{
    stackElem_t elem1 = stackPop(&spu->stk);
    stackElem_t elem2 = stackPop(&spu->stk);
    stackPush(&spu->stk, elem1 * elem2);
}

void doJMP(SPU* spu, int* i)
{
    *i = (int)spu->byte_cod[*i + 1] - 1;
}

void doJA(SPU* spu, int* i)
{
    stackElem_t elem1 = stackPop(&spu->stk);
    stackElem_t elem2 = stackPop(&spu->stk);
    if (elem2 > elem1) *i = (int)spu->byte_cod[*i + 1] - 1;
    else (*i)++;
}

void doJAE(SPU* spu, int* i)
{
    stackElem_t elem1 = stackPop(&spu->stk);
    stackElem_t elem2 = stackPop(&spu->stk);
    if (elem2 >= elem1) *i = (int)spu->byte_cod[*i + 1] - 1;
    else (*i)++;
}

void doJB(SPU* spu, int* i)
{
    stackElem_t elem1 = stackPop(&spu->stk);
    stackElem_t elem2 = stackPop(&spu->stk);
    if (elem2 < elem1) *i = (int)spu->byte_cod[*i + 1] - 1;
    else (*i)++;
}

void doJBE(SPU* spu, int* i)
{
    stackElem_t elem1 = stackPop(&spu->stk);
    stackElem_t elem2 = stackPop(&spu->stk);
    if (elem2 <= elem1) *i = (int)spu->byte_cod[*i + 1] - 1;
    else (*i)++;
}

void doJE(SPU* spu, int* i)
{
    stackElem_t elem1 = stackPop(&spu->stk);
    stackElem_t elem2 = stackPop(&spu->stk);
    if (fabs(elem2 - elem1) < EPS) *i = (int)spu->byte_cod[*i + 1] - 1;
    else (*i)++;
}

void doJNE(SPU* spu, int* i)
{
    stackElem_t elem1 = stackPop(&spu->stk);
    stackElem_t elem2 = stackPop(&spu->stk);
    if (fabs(elem2 - elem1) >= EPS) *i = (int)spu->byte_cod[*i + 1] - 1;
    else (*i)++;
}

void doIN(SPU* spu)
{
    stackElem_t elem = 0;
    printf("Type for command [IN]: ");
    scanf("%lf", &elem);
    printf("\n");
    stackPush(&spu->stk, elem);
}

void doCALL(SPU* spu, int* i)
{
    stackPush(&spu->reverse_go, *i);
    *i = (int)spu->byte_cod[*i + 1] - 1;
}

void doRET(SPU* spu, int* i)
{
    *i = stackPop(&spu->reverse_go) + 1;
}

void doPUSHm(SPU* spu, int* i)
{
    switch ((int)spu->byte_cod[++(*i)]) 
    {
        case 1: stackPush(&spu->stk, spu->RAM[(int)spu->regs.ax]); break;
        case 2: stackPush(&spu->stk, spu->RAM[(int)spu->regs.bx]); break;
        case 3: stackPush(&spu->stk, spu->RAM[(int)spu->regs.cx]); break;
        case 4: stackPush(&spu->stk, spu->RAM[(int)spu->regs.dx]); break;
        case 5: stackPush(&spu->stk, spu->RAM[(int)spu->regs.bp]); break;
    }
}
void doPOPm(SPU* spu, int* i)
{   
    switch ((int)spu->byte_cod[++(*i)]) 
    {
        case 1: spu->RAM[(int)spu->regs.ax] = stackPop(&spu->stk); break;
        case 2: spu->RAM[(int)spu->regs.bx] = stackPop(&spu->stk); break;
        case 3: spu->RAM[(int)spu->regs.cx] = stackPop(&spu->stk); break;
        case 4: spu->RAM[(int)spu->regs.dx] = stackPop(&spu->stk); break;
        case 5: spu->RAM[(int)spu->regs.bp] = stackPop(&spu->stk); break;
    }
}
void doMOD(SPU* spu)
{
    stackElem_t elem1 = stackPop(&spu->stk);
    stackElem_t elem2 = stackPop(&spu->stk);
    stackPush(&spu->stk, fmod(elem2, elem1));
}
void doSQRT(SPU* spu)
{
    stackElem_t elem = stackPop(&spu->stk);
    stackPush(&spu->stk, sqrt(elem));
}
void doSIN(SPU* spu)
{
    stackElem_t elem = stackPop(&spu->stk);
    stackPush(&spu->stk, sin(elem));
}
void doCOS(SPU* spu)
{
    stackElem_t elem = stackPop(&spu->stk);
    stackPush(&spu->stk, cos(elem));
}
void doTG(SPU* spu)
{
    stackElem_t elem = stackPop(&spu->stk);
    stackPush(&spu->stk, tan(elem));
}
void doCTG(SPU* spu)
{
    stackElem_t elem = stackPop(&spu->stk);
    stackPush(&spu->stk, 1.0 / tan(elem));
}
void doSH(SPU* spu)
{
    stackElem_t elem = stackPop(&spu->stk);
    stackPush(&spu->stk, sinh(elem));
}
void doCH(SPU* spu)
{
    stackElem_t elem = stackPop(&spu->stk);
    stackPush(&spu->stk, cosh(elem));
}

int cpDump(SPU* spu, int num) 
{
    FILE* file = fopen(file_dump, "a");
    fprintf(file, "void Dump (SPU* spu) {\n");
    fprintf(file, " [Ax] = %lg\n", spu->regs.ax);
    fprintf(file, " [Bx] = %lg\n", spu->regs.bx);
    fprintf(file, " [Cx] = %lg\n", spu->regs.cx);
    fprintf(file, " [Dx] = %lg\n", spu->regs.dx);
    fprintf(file, " [Bp] = %lg\n", spu->regs.bp);

    fprintf(file, "\nlabels:\n");
    for (int i = 0; i < MAX_LABELS; i++) fprintf(file, "[%2.0d]", i);

    fprintf(file, "\n");
    for (int i = 0; i < MAX_LABELS; i++) fprintf(file, "[%2.d]", spu->labels[i].addr);


    fprintf(file, "\nRAM:\n");
    for (int i = 0; i < MAX_RAM; i++) fprintf(file, "[%3.0d]", i);
    fprintf(file, "\n");
    for (int i = 0; i < MAX_RAM; i++) fprintf(file, "[%3.0f]", spu->RAM[i]);


    fprintf(file, "\nbyteCode:\n[NUMs]:");
    for (int i = 0; i < spu->count_elems; i++) fprintf(file, "[%3.d]", i);

    fprintf(file, "\n[VALs]:");
    for (int i = 0; i < spu->count_elems; i++) fprintf(file, "[%3.lf]", spu->byte_cod[i]);

    fprintf(file, "\n");
    for (int i = 0; i < num * 5 + 7; i++) fprintf(file, " ");

    fprintf(file, " /|\\\n\n stk {\n");
    for (int i = 0; i < spu->stk.size; i++) fprintf(file, "\t\t*[%d] = %lg\n", i, spu->stk.info[i]);
    fprintf(file, "\t}\n}\n");

    fclose(file);
    return 0;
}





