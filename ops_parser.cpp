#include "compilator.h"


const opEntry_t optable[] =
{
    { OP_ADD,      "+",       1 },
    { OP_SUB,      "-",       1 },
    { OP_DIV,      "/",       1 },
    { OP_MUL,      "*",       1 },
    { OP_DEG,      "^",       1 },
    { OP_SQRT,     "SQRT",    4 },
    { OP_PRINT,    "print",   5 },
    { OP_SIN,      "sin",     3 },
    { OP_COS,      "cos",     3 },
    { OP_TG,       "tg",      2 },
    { OP_CTG,      "ctg",     3 },
    { OP_SH,       "sh",      2 },
    { OP_CH,       "ch",      2 },
    { OP_DIFF,     "\'",      1 },
    { OP_IF,       "if",      2 },
    { OP_EQL,      "==",      2 },
    { OP_ASGN,     "=",       1 },
    { OP_LEFT_BR,  "(",       1 },
    { OP_RGHT_BR,  ")",       1 },
    { OP_DOLLAR,   "$",       1 },
    { OP_GR_EQL,   ">=",      2 },
    { OP_LS_EQL,   "<=",      2 },
    { OP_GREAT,    ">",       1 },
    { OP_LESS,     "<",       1 },
    { OP_L_FIG_BR, "{",       1 },
    { OP_R_FIG_BR, "}",       1 },
    { OP_STMT,     ";",       1 },
    { OP_FUNC,     "func",    4 },
    { OP_PARM,     "params",  6 },
    { OP_COMMA,    ",",       1 },
    { OP_CALL,     "call",    4 },
    { OP_RTRN,     "return",  6 },
    { OP_UNKNOWN,  NULL,      0 }
};