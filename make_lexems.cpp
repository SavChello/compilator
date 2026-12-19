#include "compilator.h"

void syntaxError(const Parse_t* str)
{
    printf("Lexems Syntax Error at pos %d: \"%s\"\n", str->p, str->s + str->p);
    
}

Node_t* nodeLexems(Parse_t* str)
{
    Node_t* tokens = (Node_t*) calloc(MAX_SIZE, sizeof(Node_t));
    if (!tokens) return NULL;
    //assert(str && tokens);
    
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
        else
        {
            node = nodeOperation(str);
            if (node.type == TYPE_OP && node.data.op == OP_UNKNOWN)
            {
                if (varCharLen(str->s + str->p) > 0)
                    node = nodeVar(str);
                else
                    syntaxError(str);
            }
        }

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
    while (str->s[str->p] != '\0')
    {
        if (isspace((unsigned char)str->s[str->p]))
            str->p++;
        else if (strncmp(str->s + str->p, "и", 2) == 0)
            str->p += 2;
        else if (strncmp(str->s + str->p, "раза", 8) == 0)
            str->p += 8;
        else if (strncmp(str->s + str->p, "раз", 6) == 0)
            str->p += 6;
        else
            break;
    }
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

size_t varCharLen(const char* s) 
{
    uint8_t b0 = (uint8_t)s[0];
    if (isalnum(b0) || b0 == '_') 
        return 1;
    if ((b0 == 0xD0 || b0 == 0xD1) && s[1] != '\0') 
        return 2;
    return 0;
}

Node_t nodeVar(Parse_t* str)
{
    char var[256] = {};
    size_t offset = 0;
    size_t step = 0;
    
    const char* start = str->s + str->p;
    
    do 
    {
        step = varCharLen(start + offset);
        offset += step;
    } while (step > 0 && offset + step < sizeof(var));

    if (offset == 0)
    {
        syntaxError(str);
        return nodeNull();
    }

    var[offset] = '\0';
    memcpy(var, start, offset);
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
    char* end = NULL;
    double val = strtod(str->s + str->p, &end);
    str->p = end - str->s;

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
    //syntaxError(str);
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