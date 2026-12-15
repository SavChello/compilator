// FIXME: compilation error
// g++ -o vm -DFLAG_DEBUG disasm.cpp asm.cpp vm.cpp  - красивый дамп всего
// g++ -o vm stacks.cpp disasm.cpp asm.cpp vm.cpp              - нет дебага
#pragma once
#include "stack.h"


enum AsmFuncs 
{
    ASM_ADD   = 0,   // сложение
    ASM_SUB   = 1,   // вычитание
    ASM_DIV   = 2,   // деление
    ASM_MUT   = 3,   // умножение
    ASM_SQRT  = 4,   // корень
    ASM_HLT   = 5,   // выключение
    ASM_PUSH  = 6,   // добавление в стек
    ASM_OUT   = 7,   // вывод значения
    ASM_POP   = 8,   // регистровое заполнение
    ASM_PUSHr = 9,   // передача по регистру
    ASM_JMP   = 10,  // переход по метке
    ASM_JA    = 11,  // переход если больше
    ASM_JAE   = 12,  // переход если больше равно
    ASM_JB    = 13,  // переход если меньше
    ASM_JBE   = 14,  // переход если меньше равно
    ASM_JE    = 15,  // переход если равно
    ASM_JNE   = 16,  // переход если не равно
    ASM_LAB   = 17,  // :метка
    ASM_IN    = 18,  // ввод с клавиатуры в стек
    ASM_CALL  = 19,  // вызов функции
    ASM_RET   = 20,  // выход из функции
    ASM_PUSHm = 21,
    ASM_POPm  = 22,
    ASM_MOD   = 23,
    ASM_UNKNOWN = 24
};

// FIXME: enum mangling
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

// FIXME: use UPPERCASE for consts
const int count_elem_stk = 10;
const int count_labels = 5;
const int max_labels = 10;
const int max_ram = 100;

// TODO: naming: maybe SPU - soft processor unit, not central
struct CPU 
{
    stacks_t stk;
    
    stacks_t reverse_go;
    stackElem_t* byte_cod;
    stackElem_t ram[max_ram];
    registr_t regs;

    Label_t labels[max_labels];
    size_t labels_cnt;

    size_t count_elems;
};

struct Label_t
{
    char* name[32];
    int* addr;
};

struct RAM_t
{
    char* data[max_ram];
    size_t size;
    size_t label_cnt;
};

// TODO: declare define in cpp
#define RED               "\033[31m"
#define DEFAULT           "\033[0m"

const char* const file_dump = "log.txt";



int    asmToByte(char* str_code, CPU* cpu, int* count);
int    byteCode(CPU* cpu);
int    initCPU(CPU* cpu, char* text_buffer);
void   destructCPU(CPU* cpu);
int    countEnters(char* buffer, size_t count_chars);
size_t readFile(char* filename, char** buffer);
int    cpDump(CPU* cpu, int num);
// TODO: 'do*' functions may be made static
void   doPUSH  (CPU* cpu, int* i);
void   doADD   (CPU* cpu);
void   doSUB   (CPU* cpu);
void   doDIV   (CPU* cpu);
void   doOUT   (CPU* cpu);
void   doPOP   (CPU* cpu, int* i);
void   doPUSHr (CPU* cpu, int* i);
void   doMUT   (CPU* cpu);
void   doJMP   (CPU* cpu, int* i);
void   doJA    (CPU* cpu, int* i);
void   doJAE   (CPU* cpu, int* i);
void   doJB    (CPU* cpu, int* i);
void   doJBE   (CPU* cpu, int* i);
void   doJE    (CPU* cpu, int* i);
void   doJNE   (CPU* cpu, int* i);
void   doIN    (CPU* cpu);
void   doCALL  (CPU* cpu, int* i);
void   doRET   (CPU* cpu, int* i);
void   doPUSHm (CPU* cpu, int* i);
void   doPOPm  (CPU* cpu, int* i);
void   doMOD   (CPU* cpu);
void   doSQRT  (CPU* cpu);
