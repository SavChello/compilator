#include "compilator.h"

Node_t* nodeAlloc(Types type, Node_t* left, Node_t* right)  
{
    Node_t *node  = (Node_t*) calloc(1, sizeof(Node_t));
    nodeAssert(node);

    node->type = type;
    if (left)  left->parent  = node;
    if (right) right->parent = node;

    return node;
}

Node_t* nodeNewOper(Operations data, Node_t* left, Node_t* right) 
{
    Node_t* node = nodeAlloc(TYPE_OP, left, right);
    nodeAssert(node);
    
    node->data.op = data;
    node->left  = left;
    node->right = right;
    return node;
}

Node_t* nodeNewElem(elem_t data) 
{
    Node_t* node = nodeAlloc(TYPE_CONST, NULL, NULL);
    nodeAssert(node);
    
    node->data.elem = data;
    return node;
}

Node_t* nodeNewVars(const char* data) 
{
    Node_t* node = nodeAlloc(TYPE_VAR, NULL, NULL);
    nodeAssert(node);

    node->data.var = strdup(data);
    return node;
}

Node_t* nodeCopy(const Node_t* node)
{
	//nodeAssert(node);
    if (!node) return NULL;

    switch (node->type) 
    {
        case TYPE_OP:    return nodeNewOper(node->data.op, nodeCopy(node->left), nodeCopy(node->right)); 
        case TYPE_CONST: return nodeNewElem(node->data.elem); 
        case TYPE_VAR:   return nodeNewVars(node->data.var); 
    }
}

void nodeAssert(const Node_t* node)
{
    assert(node);
}

void nodeDestruct(Node_t* node) 
{
    if (!node) return ;

    nodeDestruct(node->left);
    nodeDestruct(node->right);

    if (node->type == TYPE_VAR) free(node->data.var);
    free(node);
    
}

char* strRead(const char* file_name) 
{
    char* buffer = nullptr; 
    FILE* file = fopen(file_name, "r");
    if (!file) return NULL;

    struct stat file_info;
    fstat(fileno(file), &file_info);

    buffer = (char*) calloc(1, (size_t)(file_info.st_size) + 1); //TODO: прочитать что делает каллок -- потом спрошу
    if (!buffer) return NULL;

    size_t count_chars = fread(buffer, 1, (size_t)(file_info.st_size), file);
    (buffer)[count_chars] = '\0';
    fclose(file);

    return buffer;
}

Parse_t parseStrInit(const char* file_name)
{
    Parse_t str;
    
    char* buf = strRead(file_name);
    str.p = 0;
    if (!buf) 
    {
        str.s = NULL;
        return str;
    }
    str.s = buf;
    return str;
}