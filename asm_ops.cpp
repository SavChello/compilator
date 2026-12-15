#include "parse.h"

const asmEntry_t asmtable[] =
{
    { ASM_ADD,     "ADD",   3 },
    { ASM_SUB,     "SUB",   3 },
    { ASM_DIV,     "DIV",   3 },
    { ASM_MUT,     "MUT",   3 },
    { ASM_SQRT,    "SQRT",  4 },
    { ASM_HLT,     "HLT",   3 },
    { ASM_PUSH,    "PUSH",  4 },
    { ASM_OUT,     "OUT",   3 },
    { ASM_POP,     "POP",   3 },
    { ASM_PUSHr,   "PUSH",  4 },
    { ASM_JMP,     "JMP",   3 },
    { ASM_JA,      "JA",    2 },
    { ASM_JAE,     "JAE",   3 },
    { ASM_JB,      "JB",    2 },
    { ASM_JBE,     "JBE",   3 },
    { ASM_JE,      "JE",    2 },
    { ASM_JNE,     "JNE",   3 },
    { ASM_LAB,     ":",     1 },
    { ASM_IN,      "IN",    2 },
    { ASM_CALL,    "CALL",  4 },
    { ASM_RET,     "RET",   3 },
    { ASM_PUSHm,   "PUSHm", 5 },
    { ASM_POPm,    "POPm",  4 },
    { ASM_MOD,     "MOD",   3 },
    { ASM_UNKNOWN, NULL,    0 }
};