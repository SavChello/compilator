#include "parse.h"

void syntaxError(const Parse_t* str)
{
    printf("Syntax Error at pos %d: \"%s\"\n", str->p, str->s + str->p);
}

bool comparison(const char* oper, Parse_t* str)
{   
    size_t len = strlen(oper);
    skipSpace(str);
    if (strncmp(str->s + str->p, oper, len) == 0)
    {
        str->p += len;
        skipSpace(str);
        return true;
    }
    return false;
}

void skipSpace(Parse_t* str)
{
    while(isspace(str->s[str->p]))
        str->p++;
}


Node_t* getG(const char* arr, Parse_t* str)
{
    str->s = arr;
    str->p = 0;
    skipSpace(str);
    Node_t* val = getOp(str);
    if (str->s[str->p] != '$')
        syntaxError(str);
    str->p++;
    
    assert(val);
    return val;
}


Node_t* getN(Parse_t* str) 
{
    int val = 0;
    
    while ('0' <= str->s[str->p] && str->s[str->p] <= '9') 
    {
        val = val * 10 + str->s[str->p] - '0';
        str->p++;
    }
    
    Node_t* create_node = _NUM(val);
    skipSpace(str);
    return create_node;
}

Node_t* getV(Parse_t* str)
{
    char var[256] = {};
    int offset = 0;
    
    if (sscanf(str->s + str->p, "%255[A-Za-z]%n", var, &offset) != 1)
    {
        syntaxError(str);
        return NULL;
    }
    str->p += offset;
    Node_t* node = _VAR(var);
    assert(node);

    skipSpace(str);
    if (comparison(PARSE_DIFF, str)) return _DIFF(node);

    return node;
}

Node_t* getOp(Parse_t* str)
{
    if (comparison(PARSE_IF, str)) return getIf(str);

    return getA(str);
}

Node_t* getIf(Parse_t* str)
{
    if (comparison("(", str))
    {
        Node_t* val1 = getE(str);

        if (comparison(PARSE_EQL, str))
        {   
            Node_t* val3 = getE(str);
            val1 = _EQL(val1, val3);
        }
        else if (comparison(PARSE_GR_EQL, str))
        {   
            Node_t* val3 = getE(str);
            val1 = _G_EQL(val1, val3);
        }
        else if (comparison(PARSE_LS_EQL, str))
        {   
            Node_t* val3 = getE(str);
            val1 = _L_EQL(val1, val3);
        }
        else if (comparison(PARSE_GREAT, str))
        {   
            Node_t* val3 = getE(str);
            val1 = _GRT(val1, val3);
        }
        else if (comparison(PARSE_LESS, str))
        {   
            Node_t* val3 = getE(str);
            val1 = _LES(val1, val3);
        }
        if (str->s[str->p] == ')')
        {   
            str->p++;
            skipSpace(str);
            Node_t* val2 = getA(str);
            return _IF(val1, val2);
        }
    }
    syntaxError(str);
    return NULL;
}

Node_t* getA(Parse_t* str)
{
    Node_t* val1 = getE(str);
    if (comparison(PARSE_ASGN, str))
    {
        Node_t* val2 = getE(str);
        return _ASGN(val1, val2);
    }
    return val1;
}

Node_t* getE(Parse_t* str) 
{
    Node_t* val = getT(str);

    while (1)
    {
        if (comparison(PARSE_ADD, str))
            val = _ADD(val, getT(str));
        else if (comparison(PARSE_SUB, str))
            val = _SUB(val, getT(str));
        else
            break;
    }
    
    return val;
}

Node_t* getT(Parse_t* str)
{
    Node_t* val = getD(str);

    while (1)
    {
        if (comparison(PARSE_MUL, str))
            val = _MUL(val, getD(str));
        else if (comparison(PARSE_DIV, str))
            val = _DIV(val, getD(str));
        else
            break;
    }
    
    return val;
}

Node_t* getD(Parse_t* str)
{
    Node_t* val = getP(str);

    while (comparison(PARSE_DEG, str))
    {
        val = _DEG(val, getP(str));
    }
    
    return val;
}



Node_t* getP(Parse_t* str)
{
    if (comparison("(", str))
    {   
        Node_t* node = getE(str);
        if (str->s[str->p] != ')') syntaxError(str); 
        str->p++;
        skipSpace(str);
        
        if (comparison(PARSE_DIFF, str))
            return _DIFF(node);
        
        return node;
    }
    
    if (('A' <= str->s[str->p] && str->s[str->p] <= 'Z') || 
        ('a' <= str->s[str->p] && str->s[str->p] <= 'z')) 
        return getV(str);
    if ('0' <= str->s[str->p] && str->s[str->p] <= '9')
        return getN(str); 
    syntaxError(str);
    return NULL;
}

