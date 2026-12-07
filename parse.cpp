#include "parse.h"


void syntaxError()
{
    printf("Syntax Error\n");
}

bool comparison(const char* oper, Parse_t* str)
{   
    bool f = strncmp(str->s + str->p, oper, strlen(oper)) == 0;
    if (f) 
        str->p += strlen(oper);

    return f;
}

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
    assert(&node);
}

void nodeDestruct(Node_t* node) 
{
    if (!node) return ;

    nodeDestruct(node->left);
    nodeDestruct(node->right);

    if (node->type == TYPE_VAR) free(node->data.var);
    free(node);
    
}

Node_t* getG(const char* arr, Parse_t* str)
{
    str->s = arr;
    str->p = 0;
    Node_t* val = getOp(str);
    if (str->s[str->p] != '$')
        syntaxError();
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
    return create_node;
}

Node_t* getV(Parse_t* str)
{
    char var[256] = {};
    int offset = 0;
    
    if (sscanf(str->s + str->p, "%255[A-Za-z]%n", var, &offset) != 1)
    {
        syntaxError();
        return NULL;
    }
    str->p += offset;
    Node_t* node = _VAR(var);
    assert(node);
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
    if (str->s[str->p] == '(')
    {
        str->p++;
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
            Node_t* val2 = getA(str);
            return _IF(val1, val2);
        }
    }
    syntaxError();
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
    Node_t* V;
    while (comparison(PARSE_DEG, str))
    {
        Node_t* val2 = getP(str);
        val = _DEG(val, val2);
    }
    
    return val;
}



Node_t* getP(Parse_t* str)
{
    if (str->s[str->p] == '(')
    {
        str->p++;
        Node_t* node = getE(str);
        if (str->s[str->p] != ')') syntaxError(); 
        str->p++;
        
        if (comparison(PARSE_DIFF, str))
            return _DIFF(node);
        
        return node;
    }
    
    if (('A' <= str->s[str->p] && str->s[str->p] <= 'Z') || 
        ('a' <= str->s[str->p] && str->s[str->p] <= 'z')) 
        return getV(str);
    if ('0' <= str->s[str->p] && str->s[str->p] <= '9')
        return getN(str); 
    syntaxError();
    return NULL;
}

