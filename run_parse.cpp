#include "compilator.h"



void syntaxError_i(int i)
{
    printf("Parse Syntax Error at pos %d\n", i);
}

Operations checkMathFunc(Operations oper)
{
    if (oper == OP_SIN  ||
        oper == OP_COS  ||
        oper == OP_TG   ||
        oper == OP_CTG  ||
        oper == OP_SH   ||
        oper == OP_CH   ||
        oper == OP_SQRT ||
        oper == OP_PRINT)
        return oper;
    return OP_UNKNOWN;
}


bool comparison_op(Operations oper, Node_t* lexem, int* i)
{   
    if (lexem[*i].type == TYPE_OP && lexem[*i].data.op == oper)
    {
        (*i)++;
        return true;
    }
    return false;
}


Node_t* getG(Node_t* lexem)
{
    int i = 0;
    Node_t* val = getSeq(lexem, &i);
    if (!comparison_op(OP_DOLLAR, lexem, &i))
        syntaxError_i(i);
    
    assert(val);//TODO: assert on null file
    val = nodeCount(val);
    return val;
}


Node_t* getN(Node_t* lexem, int* i) 
{
    Node_t* create_node = _NUM(lexem[*i].data.elem);
    (*i)++;
    return create_node;
}

Node_t* getV(Node_t* lexem, int* i)
{
    Node_t* node = _VAR(lexem[*i].data.var);
    (*i)++;
    return node;
}

Node_t* getSeq(Node_t* lexem, int* i)
{
    if (!(CMP_LXM(OP_DOLLAR) || CMP_LXM(OP_R_FIG_BR) || CMP_LXM(OP_UNKNOWN)))
    {
        Node_t* left_op = getOp(lexem, i);
        if (!left_op)
            return NULL;

        if ((CMP_LXM(OP_DOLLAR) || CMP_LXM(OP_R_FIG_BR)))
            return _STMT(left_op, NULL);
        
        Node_t* right_op = getSeq(lexem, i);

        if (right_op) 
            return _STMT(left_op, right_op);
    }
    return NULL;
}

Node_t* getOp(Node_t* lexem, int* i)
{   
    if (comparison_op(OP_L_FIG_BR, lexem, i))
    {
        Node_t* node = getSeq(lexem, i);
        
        if (!comparison_op(OP_R_FIG_BR, lexem, i) || !node) SYNTAX_ERROR;
        return node;
    }
    if (comparison_op(OP_FUNC, lexem, i)) 
        return getFunc(lexem, i);

    if (comparison_op(OP_IF, lexem, i)) 
        return getIf(lexem, i);

    if (comparison_op(OP_RTRN, lexem, i))
        return getRtrn(lexem, i);

    //if (comparison_op(OP_INIT, lexem, i))
    //    return getInit(lexem, i);

    return getA(lexem, i);
}

//Node_t* getInit(Node_t* lexem, int* i)
//{
//    Node_t* node = getA(lexem, i);

//}



Node_t* getRtrn(Node_t* lexem, int* i)
{
    Node_t* node = getE(lexem, i);

    if (comparison_op(OP_STMT, lexem, i))
        return _RTRN(node);

    SYNTAX_ERROR;
}

Node_t* getFuncParms(Node_t* lexem, int* i)
{
    if (lexem[*i].type != TYPE_VAR) SYNTAX_ERROR;
    Node_t* arg = getV(lexem, i);

    if (comparison_op(OP_COMMA, lexem, i))
    {
        Node_t* next = getFuncParms(lexem, i);
        if (!next) return NULL;
        return _PARM(arg, next);
    }
    return _PARM(arg, NULL);
}

Node_t* getFunc(Node_t* lexem, int* i)
{
    if (lexem[*i].type != TYPE_VAR) SYNTAX_ERROR;
    Node_t* name = getV(lexem, i);

    if (comparison_op(OP_PARM, lexem, i))
    {
        Node_t* params = getFuncParms(lexem, i);
        if (!params) return NULL;

        name->left = params;
        params->parent = name;
    }
    if (comparison_op(OP_L_FIG_BR, lexem, i))
    {
        Node_t* body = getSeq(lexem, i);
        if (!comparison_op(OP_R_FIG_BR, lexem, i) || !body) SYNTAX_ERROR;
        return _FUNC(name, body);
    }
    SYNTAX_ERROR;
}

Node_t* getIf(Node_t* lexem, int* i)
{
    if (comparison_op(OP_LEFT_BR, lexem, i))
    {
        Node_t* val1 = getE(lexem, i);

        if (comparison_op(OP_EQL, lexem, i)) 
            val1 = _EQL(val1, getE(lexem, i));
        
        if (comparison_op(OP_RGHT_BR, lexem, i))
            return _IF(val1, getOp(lexem, i));
    }
    SYNTAX_ERROR;
}

Node_t* getCallParms(Node_t* lexem, int* i)
{
    Node_t* arg = getE(lexem, i);

    if (comparison_op(OP_COMMA, lexem, i))
    {
        Node_t* next = getCallParms(lexem, i);
        if (!next) return NULL;
        return _PARM(arg, next);
    }
    return _PARM(arg, NULL);
}

Node_t* getCall(Node_t* lexem, int* i)
{
    if (lexem[*i].type != TYPE_VAR) SYNTAX_ERROR;
    Node_t* name = getV(lexem, i);
    Node_t* params = NULL;

    if (comparison_op(OP_LEFT_BR, lexem, i))
    {
        if (!CMP_LXM(OP_RGHT_BR))
        {
            params = getCallParms(lexem, i);
            if (!params) SYNTAX_ERROR;
        }

        if (!comparison_op(OP_RGHT_BR, lexem, i)) SYNTAX_ERROR;
        return _CALL(name, params);
    }

    SYNTAX_ERROR;
}

Node_t* getMath(Node_t* lexem, int* i, Operations oper)
{
    (*i)++;
    if (comparison_op(OP_LEFT_BR, lexem, i))
    {
        Node_t* node = getE(lexem, i);
        if (!comparison_op(OP_RGHT_BR, lexem, i)) SYNTAX_ERROR;

        return nodeNewOper(oper, NULL, node);
    }
    SYNTAX_ERROR;
}

Node_t* getA(Node_t* lexem, int* i)
{
    Node_t* val1 = getE(lexem, i);
    if (comparison_op(OP_ASGN, lexem, i))
        val1 = _ASGN(val1, getE(lexem, i));

    if (comparison_op(OP_ADD_ASGN, lexem, i))
        val1 = _ASGN(val1, _ADD(_COPY(val1), getE(lexem, i)));

    if (comparison_op(OP_SUB_ASGN, lexem, i))
        val1 = _ASGN(val1, _SUB(_COPY(val1), getE(lexem, i)));

    if (comparison_op(OP_MUL_ASGN, lexem, i))
        val1 = _ASGN(val1, _MUL(_COPY(val1), getE(lexem, i)));

    if (comparison_op(OP_DIV_ASGN, lexem, i))
        val1 = _ASGN(val1, _DIV(_COPY(val1), getE(lexem, i)));

    if (comparison_op(OP_DEG_ASGN, lexem, i))
        val1 = _ASGN(val1, _DEG(_COPY(val1), getE(lexem, i)));

    if (comparison_op(OP_STMT, lexem, i))
        return val1;

    SYNTAX_ERROR;
}

Node_t* getE(Node_t* lexem, int* i) 
{
    Node_t* val = getT(lexem, i);

    while(1)
    {
        if (comparison_op(OP_ADD, lexem, i))
            val = _ADD(val, getT(lexem, i));
        else if (comparison_op(OP_SUB, lexem, i))
            val = _SUB(val, getT(lexem, i));
        else
            break;
    }
    return val;
}

Node_t* getT(Node_t* lexem, int* i)
{
    Node_t* val = getD(lexem, i);

    while(1)
    {
        if (comparison_op(OP_MUL, lexem, i))
            val = _MUL(val, getD(lexem, i));
        else if (comparison_op(OP_DIV, lexem, i))
            val = _DIV(val, getD(lexem, i));
        else
            break;
    }
    return val;
}

Node_t* getD(Node_t* lexem, int* i)
{
    Node_t* val = getP(lexem, i);

    while (comparison_op(OP_DEG, lexem, i))
        val = _DEG(val, getP(lexem, i));
    
    return val;
}

Node_t* getP(Node_t* lexem, int* i)
{
    if (comparison_op(OP_LEFT_BR, lexem, i))
    {   
        Node_t* node = getE(lexem, i);
        if (!comparison_op(OP_RGHT_BR, lexem, i)) SYNTAX_ERROR;
        
        if (comparison_op(OP_DIFF, lexem, i)) return _DIFF(node);
        return node;
    }
    if (comparison_op(OP_CALL, lexem, i))
        return getCall(lexem, i);

    if (lexem[*i].type == TYPE_OP && 
        checkMathFunc(lexem[*i].data.op) != OP_UNKNOWN)
        return getMath(lexem, i, lexem[*i].data.op);
    
    if (lexem[*i].type == TYPE_VAR)
        return getV(lexem, i);
    
    if (lexem[*i].type == TYPE_CONST)
        return getN(lexem, i);
    
    SYNTAX_ERROR;
}
