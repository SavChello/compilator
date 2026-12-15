// -DFLAG_DEBUG 
#pragma once
#include "stack.h"


enum AsmFuncs 
{
    ASM_ADD,
    ASM_SUB,
    ASM_DIV,
    ASM_MUT,
    ASM_DEG,
    ASM_SQRT,
    ASM_OUT,
    ASM_SIN,
    ASM_COS,
    ASM_TG,
    ASM_CTG,
    ASM_SH,
    ASM_CH,
    ASM_PUSH,
    ASM_HLT,
    ASM_POP,
    ASM_PUSHr,
    ASM_JMP,
    ASM_JA,
    ASM_JAE,
    ASM_JB,
    ASM_JBE,
    ASM_JE,
    ASM_JNE,
    ASM_LAB,
    ASM_IN,
    ASM_CALL,
    ASM_RET,
    ASM_PUSHm,
    ASM_POPm,
    ASM_MOD,
    ASM_UNKNOWN
};


enum registrs 
{
    REG_AX = 1,
    REG_BX = 2,
    REG_CX = 3,
    REG_DX = 4,
    REG_BP = 5
};

struct registr_t 
{
    stackElem_t ax;
    stackElem_t bx;
    stackElem_t cx;
    stackElem_t dx;
    stackElem_t bp;
};

const int COUNT_ELEM_STK = 10;
const int COUNT_LABELS = 5;
const int MAX_LABELS = 10;
const int MAX_RAM = 80;

struct Label_t
{
    char* name;
    int addr;
};

struct SPU 
{
    stacks_t stk;
    
    stacks_t reverse_go;
    stackElem_t* byte_cod;
    stackElem_t RAM[MAX_RAM];
    registr_t regs;

    Label_t labels[MAX_LABELS];
    size_t labels_cnt;

    size_t count_elems;
};


struct RAM_t
{
    char* data[MAX_RAM];
    size_t size;
    size_t label_cnt;
};

#define RED     "\033[31m"
#define DEFAULT "\033[0m"

const char* const file_dump = "log.txt";



int    asmToByte(char* str_code, SPU* spu, int* count);
int    byteCode(SPU* spu);
int    initSPU(SPU* spu, char* text_buffer);
void   destructSPU(SPU* spu);
int    countEnters(char* buffer, size_t count_chars);
ssize_t readFile(char* filename, char** buffer);
int    cpDump(SPU* spu, int num);
// TODO: 'do*' functions may be made static
void   doPUSH  (SPU* spu, int* i);
void   doADD   (SPU* spu);
void   doSUB   (SPU* spu);
void   doDIV   (SPU* spu);
void   doOUT   (SPU* spu);
void   doPOP   (SPU* spu, int* i);
void   doPUSHr (SPU* spu, int* i);
void   doMUT   (SPU* spu);
void   doJMP   (SPU* spu, int* i);
void   doJA    (SPU* spu, int* i);
void   doJAE   (SPU* spu, int* i);
void   doJB    (SPU* spu, int* i);
void   doJBE   (SPU* spu, int* i);
void   doJE    (SPU* spu, int* i);
void   doJNE   (SPU* spu, int* i);
void   doIN    (SPU* spu);
void   doCALL  (SPU* spu, int* i);
void   doRET   (SPU* spu, int* i);
void   doPUSHm (SPU* spu, int* i);
void   doPOPm  (SPU* spu, int* i);
void   doMOD   (SPU* spu);
void   doSQRT  (SPU* spu);
void   doSIN   (SPU* spu);
void   doCOS   (SPU* spu);
void   doTG    (SPU* spu);
void   doCTG   (SPU* spu);
void   doSH    (SPU* spu);
void   doCH    (SPU* spu);
void   doDEG   (SPU* spu);