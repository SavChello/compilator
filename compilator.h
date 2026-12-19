#pragma once

#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <assert.h>
#include <ctype.h>
#include <sys/stat.h>

#include "stack.h"
#include "pc.h"

typedef double elem_t;

enum PtrTypes
{
    PTR_BRACKETS,
    PTR_ALPHA,
    PTR_DIGIT,
    PTR_ELSE
};

enum Types
{
    TYPE_OP,
    TYPE_CONST,
    TYPE_VAR
};

enum Operations 
{
    OP_ADD = 0,  // сложение
    OP_SUB,      // вычитание
    OP_DIV,      // деление
    OP_MUL,      // умножение
    OP_DEG,
    OP_SQRT,     // корень 
    OP_PRINT,
    OP_SIN,
    OP_COS,
    OP_TG,
    OP_CTG,
    OP_SH,
    OP_CH,      
    OP_DIFF,     
    OP_IF,     
    OP_EQL,       
    OP_ASGN,
    OP_ADD_ASGN,
    OP_SUB_ASGN,      
    OP_DIV_ASGN,   
    OP_MUL_ASGN,      
    OP_DEG_ASGN,
    OP_LEFT_BR,
    OP_RGHT_BR,
    OP_DOLLAR,
    OP_GR_EQL,   // больше равно
    OP_LS_EQL,   // меньше равно
    OP_GREAT,    // больше
    OP_LESS,     // меньше
    OP_L_FIG_BR, // {
    OP_R_FIG_BR, // }
    OP_STMT,     // ;
    OP_FUNC,
    OP_PARM,
    OP_COMMA,
    OP_CALL,
    OP_RTRN,
    OP_INIT,
    OP_UNKNOWN
};

struct Parse_t
{
    const char* s;
    int p;
};



union val_t 
{
    Operations op;
    elem_t elem;
    char* var;
};

struct Node_t
{
    Types type;
    val_t data;
    
    Node_t* left;
    Node_t* right;
    Node_t* parent;
};



struct opEntry_t
{
    Operations  op;
    const char* text;
    size_t      len;
};

struct asmEntry_t
{
    AsmFuncs    op;
    const char* text;
    size_t      len;
};

extern const opEntry_t  optable[];
extern const asmEntry_t asmtable[];




const int MAX_SIZE = 256;
#define NODE_PRINT(node, data_type, percent, data, graph)                                                   \
    fprintf(                                                                                                \
        graph,                                                                                              \
        "node%p [shape=none, margin=0, label=<\n"                                                           \
        "<table border=\"0\" cellborder=\"1\" cellspacing=\"0\" "                                           \
        "cellpadding=\"4\" bgcolor=\"#99FF99\">\n"                                                          \
        "<tr><td colspan=\"2\"><b>%s</b></td></tr>\n"                                                       \
        "<tr><td colspan=\"2\"><b>" percent "</b></td></tr>\n"                                              \
        "<tr><td colspan=\"2\">%p</td></tr>\n"                                                              \
        "<tr> <td>%p</td> <td>%p</td> </tr>\n</table>\n>];\n",                                              \
        (void*)node, data_type, data, (void*)node,                                                          \
        (void*)node->left, (void*)node->right                                                               \
    )

#define CMP_LXM(oper)     (lexem[*i].type == TYPE_OP && lexem[*i].data.op == oper)
#define SYNTAX_ERROR      do { syntaxError_i(*i); return NULL; } while(0)

// FIXME: rename -> ASGN_()
#define _ASGN(L, R)  nodeNewOper(OP_ASGN, L, R)
#define _EQL(L, R)   nodeNewOper(OP_EQL, L, R)
#define _G_EQL(L, R) nodeNewOper(OP_GR_EQL, L, R)
#define _L_EQL(L, R) nodeNewOper(OP_LS_EQL, L, R)
#define _GRT(L, R)   nodeNewOper(OP_GREAT, L, R)
#define _LES(L, R)   nodeNewOper(OP_LESS, L, R)
#define _IF(L, R)    nodeNewOper(OP_IF, L, R)
#define _ADD(L, R)   nodeNewOper(OP_ADD, L, R)
#define _SUB(L, R)   nodeNewOper(OP_SUB, L, R)
#define _DIV(L, R)   nodeNewOper(OP_DIV, L, R)
#define _MUL(L, R)   nodeNewOper(OP_MUL, L, R)
#define _SQRT(R)     nodeNewOper(OP_SQRT, NULL, R)
#define _DEG(L, R)   nodeNewOper(OP_DEG, L, R)
#define _DIFF(L)     nodeNewOper(OP_DIFF, L, NULL)
#define _SIN(R)      nodeNewOper(OP_SIN, NULL, R)
#define _COS(R)      nodeNewOper(OP_COS, NULL, R)
#define _TG(R)       nodeNewOper(OP_TG, NULL, R)
#define _CTG(R)      nodeNewOper(OP_CTG, NULL, R)
#define _RTRN(R)     nodeNewOper(OP_RTRN, NULL, R)
#define _STMT(L, R)  nodeNewOper(OP_STMT, L, R)
#define _FUNC(L, R)  nodeNewOper(OP_FUNC, L, R)
#define _PARM(L, R)  nodeNewOper(OP_PARM, L, R)
#define _CALL(L, R)  nodeNewOper(OP_CALL, L, R)

#define _NUM(N)      nodeNewElem(N)
#define _VAR(X)      nodeNewVars(X)

#define _DL          diff(node->left)
#define _DR          diff(node->right)
#define _CL          nodeCopy(node->left)
#define _CR          nodeCopy(node->right)
#define _COPY(n)     nodeCopy(n)


void                 syntaxError    (const Parse_t* str);
void                 syntaxError_i  (int i);
Node_t*              nodeLexems     (Parse_t* str);
void                 skipComments   (Parse_t* str);
void                 skipSpace      (Parse_t* str);
int                  checkVarOp     (const char* var);
Node_t               nodeNull       ();
size_t               varCharLen     (const char* s);
Node_t               nodeVar        (Parse_t* str);
Node_t               nodeConst      (Parse_t* str);
Node_t               nodeOperation  (Parse_t* str);
Node_t*              freeLexems     (Node_t* lexems);
bool                 comparison_op  (Operations oper, Node_t* lexem, int* i);
void                 skipSpace      (Node_t* lexem, int* i);
Node_t*              nodeAlloc      (Types type, Node_t* left, Node_t* right);
Node_t*              nodeNewOper    (Operations data, Node_t* left, Node_t* right);
Node_t*              nodeNewElem    (elem_t data);
Node_t*              nodeNewVars    (const char* data);
Node_t*              nodeCopy       (const Node_t* node);
void                 nodeAssert     (const Node_t* node);
char*                strRead        (const char* file_name);
Parse_t              parseStrInit   (const char* file_name);
void                 nodeDestruct   (Node_t* node);
void                 nodeDumpInit   (Node_t* node, FILE* graph);
void                 nodeDumpLink   (Node_t* node, FILE* graph);
void                 Dump           (Node_t* node);
void                 nodeText       (Node_t* node, const char* filename);
void                 nodePrint      (Node_t* node, FILE* file);
Operations           checkMathFunc  (Operations oper);
Node_t*              diff           (Node_t* node);
bool                 nodeConvConsts (Node_t** node);
bool                 nodeConvNeutral(Node_t** node);
int                  nodeConv       (Node_t** node);
Node_t*              nodeCount      (Node_t* node);
bool                 isConst        (const Node_t* node, double value);
void                 replaceNode    (Node_t** node, Node_t* new_node);
void                 takeLeft       (Node_t** node);
void                 takeRight      (Node_t** node);
bool                 checkMul1      (Node_t** node);
bool                 checkAdd0      (Node_t** node);
bool                 checkSub0      (Node_t** node);
bool                 checkDeg1      (Node_t** node);
bool                 checkMul0      (Node_t** node);
bool                 checkDeg0      (Node_t** node);
Operations           checkBufferOp  (const char* buffer);
bool                 checkBufferNum (const char* buffer, double* val);
Node_t*              nodeASTAlloc   (const char* buffer);
Node_t*              nodeASTCreate  (const char** ptr);
void                 nodeTextReturn (Node_t* node, const char* filename);
void                 nodePrint      (Node_t* node, FILE* file);
RAM_t                astToAsm       (Node_t* ast, const char* file_name);
size_t               getVarAddr     (RAM_t* ram, const char* var);
int                  cutIndexAsm    (SPU* spu, char* buffer, size_t count_chars);
void                 redirectInt    (double num, SPU* spu, int* count);
void                 redirectReg    (char* arg, SPU* spu, int* count);
void                 redirectAdr    (AsmFuncs num, SPU* spu, int* count);
void                 astExpr        (Node_t* ast, FILE* file, RAM_t* ram);
void                 collectVars    (Node_t* ast, RAM_t* ram);
void                 emitFuncParams (Node_t* parm, FILE* file, RAM_t* ram);
void                 emitCallArgs   (Node_t* parm, FILE* file, RAM_t* ram);
void                 astMathOpers   (Node_t* ast, FILE* file, RAM_t* ram);
void                 astFUNCS_in_br (Node_t* ast, FILE* file, RAM_t* ram);
void                 astSTMT        (Node_t* ast, FILE* file, RAM_t* ram);
void                 astASGN        (Node_t* ast, FILE* file, RAM_t* ram);
void                 astIF          (Node_t* ast, FILE* file, RAM_t* ram);
void                 astFUNC        (Node_t* ast, FILE* file, RAM_t* ram);
void                 astPARM        (Node_t* ast, FILE* file, RAM_t* ram);
void                 astRTRN        (Node_t* ast, FILE* file, RAM_t* ram);
void                 astCALL        (Node_t* ast, FILE* file, RAM_t* ram);
AsmFuncs             asmFuncRet     (const char* func);
void                 astVAR         (Node_t* ast, FILE* file, RAM_t* ram);
int                  getLabelIndex  (SPU* spu, const char* name);

Node_t*              getG           (Node_t* lexem);
Node_t*              getN           (Node_t* lexem, int* i);
Node_t*              getV           (Node_t* lexem, int* i);
Node_t*              getSeq         (Node_t* lexem, int* i);
Node_t*              getOp          (Node_t* lexem, int* i);
Node_t*              getCallParms   (Node_t* lexem, int* i);
Node_t*              getFuncParms   (Node_t* lexem, int* i);
Node_t*              getRtrn        (Node_t* lexem, int* i);
Node_t*              getFunc        (Node_t* lexem, int* i);
Node_t*              getIf          (Node_t* lexem, int* i);
Node_t*              getCall        (Node_t* lexem, int* i);
Node_t*              getMath        (Node_t* lexem, int* i, Operations oper);
Node_t*              getA           (Node_t* lexem, int* i);
Node_t*              getE           (Node_t* lexem, int* i);
Node_t*              getT           (Node_t* lexem, int* i);
Node_t*              getD           (Node_t* lexem, int* i);
Node_t*              getP           (Node_t* lexem, int* i);