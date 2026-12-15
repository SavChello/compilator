#include "compilator.h"

Operations checkBufferOp(const char* buffer)
{
    for (int i = 0; optable[i].op != OP_UNKNOWN; i++)
    {
        if (strncmp(buffer, optable[i].text, optable[i].len) == 0)
            return optable[i].op;
    }
    return OP_UNKNOWN;
}

bool checkBufferNum(const char* buffer, double* val)
{
    char* endptr;
    *val = strtod(buffer, &endptr);

    if (buffer == endptr) 
        return false;
    return *endptr == '\0';
}

Node_t* nodeASTAlloc(const char* buffer)
{
    double val = 0;
    Operations op = checkBufferOp(buffer);

    if (checkBufferNum(buffer, &val))
        return _NUM(val);
    
    else if (op != OP_UNKNOWN)
        return nodeNewOper(op, NULL, NULL);

    else
        return _VAR(buffer);
}


Node_t* nodeASTCreate(const char** ptr) 
{
    int i = 0;
    char buffer[MAX_SIZE] = "";
    Node_t* node;

    if (**ptr == '(') 
    {
        buffer[0] = '\0';
        i = 0;
        *ptr += 2;

        while (**ptr != '\"') {
            buffer[i++] = **ptr;
            (*ptr)++;
        }
        buffer[i] = '\0';
        (*ptr)++;

        node = nodeASTAlloc(buffer);

        node->left  = nodeASTCreate(ptr);
        node->right = nodeASTCreate(ptr);

        if (node->left)  node->left->parent  = node;
        if (node->right) node->right->parent = node;
        if (**ptr == ')') (*ptr)++;
        return node;
    } else 
    {
        return NULL;
    }
}

void nodeTextReturn(Node_t* node, const char* filename) 
{
    FILE* file = fopen(filename, "w");
    if (!file) return;

    nodePrint(node, file);
    fclose(file);
}

void nodePrint(Node_t* node, FILE* file) 
{
    fprintf(file, "(");

    switch (node->type) 
    {
        case TYPE_OP:    fprintf(file, "\"%s\"",  optable[node->data.op].text); break;
        case TYPE_CONST: fprintf(file, "\"%lg\"", node->data.elem            ); break;
        case TYPE_VAR:   fprintf(file, "\"%s\"",  node->data.var             ); break;
    }
    if (node->left)  nodePrint(node->left,  file);
    if (node->right) nodePrint(node->right, file);
    fprintf(file, ")");
}