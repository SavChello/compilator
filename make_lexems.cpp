#include "parse.h"


Node_t* getLexems(Parse_t* str)
{
    Node_t* tokens = (Node_t*) calloc(MAX_SIZE, sizeof(Node_t));
    if (!tokens) return NULL;
    int i = 0;

    while (str->s[str->p] != '\0' && i < MAX_SIZE)
    {
        if (isspace(str->s[str->p])) 
            skipSpace(str);
        else if (isdigit(str->s[str->p]))
            tokens[i++] = getConst(str);
        else if (isalpha(str->s[str->p]))
            tokens[i++] = getVar(str);
        else if (str->s[str->p] == '/' && str->s[str->p + 1] == '*')
            skipComments(str);
        else
            tokens[i++] = getOperation(str);
    }
    return tokens;
}

void skipComments(Parse_t* str)
{   
    str->p += 2;
    while(!(str->s[str->p] == '*' && str->s[str->p + 1] == '/') && str->s[str->p] != '\0')
        str->p++;
    str->p += 2;
}

void skipSpace(Parse_t* str)
{
    while(isspace(str->s[str->p]))
        str->p++;
}

Node_t getVar(Parse_t* str)
{
    char var[256] = {};
    int offset = 0;
    
    if (sscanf(str->s + str->p, "%255[A-Za-z]%n", var, &offset) != 1)
    {
        syntaxError(str);
        return NULL;
    }
    
    Node_t op_node = getOperation(str);
    if (op_node) 
        return op_node;

    str->p += offset;

    Node_t node = {};

    node->type = TYPE_VAR;
    node->data.var = strdup(var);

    return node;
}

Node_t getConst(Parse_t* str) 
{
    int val = 0;
    while ('0' <= str->s[str->p] && str->s[str->p] <= '9') 
    {
        val = val * 10 + str->s[str->p] - '0';
        str->p++;
    }
    Node_t node = {};

    node->type = TYPE_CONST;
    node->data.elem = val;

    return node;
}

Node_t getOperation(Parse_t* str)
{
    for (int i = 0; optable[i].op != OP_UNKNOWN; i++)
    {
        if (strncmp(str->s + str->p, optable[i].text, optable[i].len) == 0)
        {
            str->p += optable[i].len;
            Node_t node = {};

            node->type = TYPE_OP;
            node->data.op = optable[i].op;

            return node;
        }
    }
    syntaxError(str);
    return NULL;
}