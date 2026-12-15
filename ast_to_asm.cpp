#include "compilator.h"




RAM_t astToAsm(Node_t* ast, const char* file_name)
{
    FILE* file = fopen(file_name, "w");
    RAM_t ram = {};
    if (!file) return ram;

    fprintf(file, "PUSH 0\nPOP BP\n");
    collectVars(ast, &ram);
    astExpr(ast, file, &ram);

    fprintf(file, "HLT\n");
    fclose(file);
    return ram;
}

size_t getVarAddr(RAM_t* ram, const char* var)
{   
    for (size_t i = 0; i < ram->size; i++)
    {
        if (strcmp(ram->data[i], var) == 0)
            return i;
    }
    if (ram->size >= MAX_RAM) assert(0);
    if (ram->size < MAX_RAM)    
        ram->data[ram->size] = strdup(var);
    ram->size++;
    return ram->size - 1;
}

void astExpr(Node_t* ast, FILE* file, RAM_t* ram)
{
    if (!ast) return ;  
    
    switch (ast->type)
    {
        case TYPE_OP:    
            switch (ast->data.op)
            {
                case OP_ADD:
                case OP_SUB:
                case OP_MUL:
                case OP_DIV:
                case OP_DEG:
                              astMathOpers(ast, file, ram);  break;
                case OP_SQRT:
                case OP_PRINT:
                case OP_SIN:
                case OP_COS:
                case OP_TG:
                case OP_CTG:
                case OP_SH:
                case OP_CH:
                              astFUNCS_in_br(ast, file, ram); break;
                case OP_STMT: astSTMT(ast, file, ram);       break;
                case OP_ASGN: astASGN(ast, file, ram);       break;
                case OP_IF:   astIF(ast, file, ram);         break;
                case OP_FUNC: astFUNC(ast, file, ram);       break;
                case OP_PARM: astPARM(ast, file, ram);       break;
                case OP_RTRN: astRTRN(ast, file, ram);       break;
                case OP_CALL: astCALL(ast, file, ram);       break;

            } break;
        case TYPE_CONST: fprintf(file, "PUSH %lg\n", ast->data.elem); break;
        case TYPE_VAR:   astVAR(ast, file, ram); break;
    }


}

void astVAR(Node_t* ast, FILE* file, RAM_t* ram)
{
    size_t n = getVarAddr(ram, ast->data.var);
    fprintf(file, "PUSH BP\nPUSH %zu\nADD\nPOP BX\n"
                  "PUSHm BX\n", n);
}

void astMathOpers(Node_t* ast, FILE* file, RAM_t* ram)
{
    if (ast->left)  astExpr(ast->left, file, ram);
    if (ast->right) astExpr(ast->right, file, ram);

    fprintf(file, "%s\n", asmtable[ast->data.op].text);
}

void astFUNCS_in_br(Node_t* ast, FILE* file, RAM_t* ram)
{
    if (ast->right) astExpr(ast->right, file, ram);

    fprintf(file, "%s\n", asmtable[ast->data.op].text);
}

void astSTMT(Node_t* ast, FILE* file, RAM_t* ram)
{
    if (ast->left)  astExpr(ast->left, file, ram);
    if (ast->right) astExpr(ast->right, file, ram);
}

void astASGN(Node_t* ast, FILE* file, RAM_t* ram)
{
    if (ast->right) astExpr(ast->right, file, ram);

    size_t n = getVarAddr(ram, ast->left->data.var);
    fprintf(file, "PUSH BP\nPUSH %zu\nADD\nPOP BX\n"
                  "POPm BX\n", n);
}

void astIF(Node_t* ast, FILE* file, RAM_t* ram)
{
    if (ast->left)
    {
        if (ast->left->left)  astExpr(ast->left->left, file, ram);
        if (ast->left->right) astExpr(ast->left->right, file, ram);

        size_t temp_label = ram->label_cnt;

        if (ast->left->type == TYPE_OP)
        {
            switch (ast->left->data.op) 
            {
                case OP_EQL:    fprintf(file, "%s", asmtable[ASM_JNE].text);  break;
                case OP_GREAT:  fprintf(file, "%s", asmtable[ASM_JBE].text);  break;
                case OP_LESS:   fprintf(file, "%s", asmtable[ASM_JAE].text);  break;
                case OP_GR_EQL: fprintf(file, "%s", asmtable[ASM_JB].text);   break;
                case OP_LS_EQL: fprintf(file, "%s", asmtable[ASM_JA].text);   break;
                default:        fprintf(file, "%s", asmtable[ASM_JMP].text);  break;
            }
        }
        fprintf(file, " :%zu\n", temp_label);
        ram->label_cnt++;

        if (ast->right) astExpr(ast->right, file, ram);
        fprintf(file, ":%zu\n",  temp_label);
    }
}

void astFUNC(Node_t* ast, FILE* file, RAM_t* ram)
{
    size_t temp_label = ram->label_cnt;
    RAM_t local_ram = {};

    fprintf(file, "JMP :%zu\n:%s\n", temp_label, ast->left->data.var);

    ram->label_cnt++;
    local_ram.label_cnt = ram->label_cnt;

    collectVars(ast->left->left, &local_ram);
    collectVars(ast->right, &local_ram);

    if (ast->left->left) emitFuncParams(ast->left->left, file, &local_ram);
    if (ast->right) astExpr(ast->right, file, &local_ram);

    fprintf(file, "RET\n:%zu\n", temp_label);
    ram->label_cnt = local_ram.label_cnt;
}

void astPARM(Node_t* ast, FILE* file, RAM_t* ram)
{
    if (ast->right) astExpr(ast->right, file, ram);
}

void astRTRN(Node_t* ast, FILE* file, RAM_t* ram)
{
    if (ast->right) astExpr(ast->right, file, ram);
    fprintf(file, "POP AX\nRET\n");
}

void astCALL(Node_t* ast, FILE* file, RAM_t* ram)
{
    emitCallArgs(ast->right, file, ram);
    fprintf(file, "PUSH BP\nPUSH %zu\nADD\nPOP BP\n"
                  "CALL :%s\n"
                  "PUSH BP\nPUSH %zu\nSUB\nPOP BP\n"
                  "PUSH AX\n", 
                  ram->size, ast->left->data.var, ram->size);
}


void collectVars(Node_t* ast, RAM_t* ram)
{   
    if (!ast || (ast->type == TYPE_OP && ast->data.op == OP_FUNC))
        return ;
    if (ast->left && !(ast->type == TYPE_OP && ast->data.op == OP_CALL))
        collectVars(ast->left, ram);
    if (ast->right)
        collectVars(ast->right, ram);
    if (ast->type == TYPE_VAR)
        getVarAddr(ram, ast->data.var);
}

// LIFO

void emitFuncParams(Node_t* parm, FILE* file, RAM_t* ram)
{
    if (!parm) return ;
    emitFuncParams(parm->right, file, ram);

    size_t n = getVarAddr(ram, parm->left->data.var);
    fprintf(file, "PUSH BP\nPUSH %zu\nADD\nPOP BP\n"
                  "POPm BP\n"
                  "PUSH BP\nPUSH %zu\nSUB\nPOP BP\n", n, n);
}

void emitCallArgs(Node_t* parm, FILE* file, RAM_t* ram)
{
    if (!parm) return ;
    astExpr(parm->left, file, ram);
    emitCallArgs(parm->right, file, ram);
}


