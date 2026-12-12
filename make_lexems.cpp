#include "parse.h"

void syntaxError(const Parse_t* str)
{
    printf("Lexems Syntax Error at pos %d: \"%s\"\n", str->p, str->s + str->p);
}

Node_t* nodeLexems(Parse_t* str)
{
    Node_t* tokens = (Node_t*) calloc(MAX_SIZE, sizeof(Node_t));
    if (!tokens) return NULL;

    Node_t node = nodeNull();
    int i = 0;

    while (str->s[str->p] != '\0' && i < MAX_SIZE - 1)
    {   
        node = {};
        if (isspace(str->s[str->p])) 
        {
            skipSpace(str);
            continue;
        }
        else if (str->s[str->p] == '/' && str->s[str->p + 1] == '*')
        {
            skipComments(str);
            continue;
        }

        else if (isdigit(str->s[str->p]))
            node = nodeConst(str);
        else if (isalpha(str->s[str->p]))
            node = nodeVar(str);
        else
            node = nodeOperation(str);

        if (node.type == TYPE_OP && node.data.op == OP_UNKNOWN) 
            return freeLexems(tokens);
            
        tokens[i++] = node;
    }
    tokens[i] = nodeNull();
    return tokens;
}

void skipComments(Parse_t* str)
{   
    str->p += 2;
    while(!(str->s[str->p] == '*' && str->s[str->p + 1] == '/') && str->s[str->p] != '\0')
        str->p++;

    if (str->s[str->p] != '\0') str->p += 2;
    else syntaxError(str);
}

void skipSpace(Parse_t* str)
{
    while(isspace(str->s[str->p]))
        str->p++;
}

int checkVarOp(const char* var)
{
    for (int i = 0; optable[i].op != OP_UNKNOWN; i++)
    {
        if (strcmp(var, optable[i].text) == 0)
            return i;
    }
    return -1;
}

Node_t nodeNull()
{
    Node_t node_null = {};
    
    node_null.type = TYPE_OP;
    node_null.data.op = OP_UNKNOWN;

    return node_null;
}

Node_t nodeVar(Parse_t* str)
{
    char var[256] = {};
    int offset = 0;
    
    if (sscanf(str->s + str->p, "%255[A-Za-z]%n", var, &offset) != 1)
    {
        syntaxError(str);
        return nodeNull();
    }

    str->p += offset;

    int num_op = checkVarOp(var);
    if (num_op != -1) 
    {
        Node_t node_op = {};

        node_op.type = TYPE_OP;
        node_op.data.op = optable[num_op].op; 

        return node_op;  
    }

    Node_t node = {};

    node.type = TYPE_VAR;
    node.data.var = strdup(var);

    return node;
}

Node_t nodeConst(Parse_t* str) 
{
    int val = 0;
    while ('0' <= str->s[str->p] && str->s[str->p] <= '9') 
    {
        val = val * 10 + str->s[str->p] - '0';
        str->p++;
    }
    Node_t node = {};

    node.type = TYPE_CONST;
    node.data.elem = val;

    return node;
}

Node_t nodeOperation(Parse_t* str)
{
    for (int i = 0; optable[i].op != OP_UNKNOWN; i++)
    {
        if (strncmp(str->s + str->p, optable[i].text, optable[i].len) == 0)
        {
            str->p += optable[i].len;
            Node_t node = {};

            node.type = TYPE_OP;
            node.data.op = optable[i].op;

            return node;
        }
    }
    syntaxError(str);
    return nodeNull();
}

Node_t* freeLexems(Node_t* lexems)
{
    for (int i = 0; lexems[i].data.op != OP_UNKNOWN; i++)
    {
        if (lexems[i].type == TYPE_VAR) 
            free(lexems[i].data.var);
    }
    free(lexems);
    return NULL;
}