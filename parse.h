#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <assert.h>
#include <ctype.h>
#include <sys/stat.h>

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
    OP_ADD = 0,      // сложение
    OP_SUB,      // вычитание
    OP_DIV,      // деление
    OP_MUL,      // умножение
    OP_SQRT,     // корень 
    OP_DEG,      // степень
    OP_DIFF,     // дифференцирование
    OP_IF,       // если
    OP_EQL,      // сравнение  
    OP_ASGN,     // присваивание
    OP_LEFT_BR,
    OP_RGHT_BR,
    OP_DOLLAR,
    OP_SIN,
    OP_COS,
    OP_TG,
    OP_CTG,
    OP_SH,
    OP_CH,
    //OP_GR_EQL,   // больше равно
    //OP_LS_EQL,   // меньше равно
    //OP_GREAT,    // больше
    //OP_LESS,     // меньше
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

extern const OpEntry optable[];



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

#define _NUM(N)      nodeNewElem(N)
#define _VAR(X)      nodeNewVars(X)

#define _DL          diff(node->left)
#define _DR          diff(node->right)
#define _CL          nodeCopy(node->left)
#define _CR          nodeCopy(node->right)


void                 syntaxError    (const Parse_t* str);
Node_t*              getLexems      (Parse_t* str);
void                 skipComments   (Parse_t* str);
void                 skipSpace      (Parse_t* str);
Node_t               getVar         (Parse_t* str);
Node_t               getConst       (Parse_t* str);
Node_t               getOperation   (Parse_t* str);
bool                 comparison     (const char* oper, Parse_t* parse);
void                 skipSpace      (Parse_t* str);
Node_t*              nodeAlloc      (Types type, Node_t* left, Node_t* right);
Node_t*              nodeNewOper    (Operations data, Node_t* left, Node_t* right);
Node_t*              nodeNewElem    (elem_t data);
Node_t*              nodeNewVars    (const char* data);
Node_t*              nodeCopy       (const Node_t* node);
const char*          dumpOperations (Operations data);
void                 nodeAssert     (const Node_t* node);
char*                strRead        (const char* file_name);
void                 nodeDestruct   (Node_t* node);
void                 nodeDumpInit   (Node_t* node, FILE* graph);
void                 nodeDumpLink   (Node_t* node, FILE* graph);
void                 Dump           (Node_t* node);
void                 nodeText       (Node_t* node, const char* filename);
void                 nodePrint      (Node_t* node, FILE* file);

Node_t*              getG           (const char* arr, Parse_t* str);
Node_t*              getN           (Parse_t* str);
Node_t*              getV           (Parse_t* str);
Node_t*              getOp          (Parse_t* str);
Node_t*              getIf          (Parse_t* str);
Node_t*              getA           (Parse_t* str);
Node_t*              getE           (Parse_t* str);
Node_t*              getT           (Parse_t* str);
Node_t*              getD           (Parse_t* str);
Node_t*              getP           (Parse_t* str);
