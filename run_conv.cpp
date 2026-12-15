#include "compilator.h"


Node_t* diff(Node_t* node) 
{
	nodeAssert(node);
    switch (node->type) 
    {
        case TYPE_CONST: return _NUM(0);
        case TYPE_VAR:   return _NUM(1);
        case TYPE_OP:
            switch (node->data.op) 
            {
                case OP_ADD:  return _ADD(_DL, _DR);
                case OP_SUB:  return _SUB(_DL, _DR);
                case OP_DIV:  return _DIV(_SUB(_MUL(_DL, _CR), _MUL(_CL, _DR)), 
                                       _DEG(_CR, _NUM(2)) );
                case OP_MUL:  return _ADD(_MUL(_DL, _CR), _MUL(_CL, _DR));
                case OP_SQRT: return _MUL(_DIV(_NUM(0.5), _SQRT(_CR)), _DR);
                case OP_DEG:  return _MUL(_MUL(_CR, _DEG(_CL, _SUB(_CR, _NUM(1)))), _DL);
                case OP_DIFF: return _DIFF(_CL);
                case OP_SIN:  return _MUL(_COS(_CR), _DR);
                case OP_COS:  return _MUL(_MUL(_NUM(-1), _SIN(_CR)), _DR);
                case OP_TG:   return _DIV(_DR, _DEG(_COS(_CR) , _NUM(2)));
                default: break;
            }
        default: break;
    }
    return node;
}

bool nodeConvConsts(Node_t** node)
{   
    bool v1 = false;
    bool v2 = false;
    if (!*node) return false;
    if ((*node)->left)  v1 = nodeConvConsts(&(*node)->left);
    if ((*node)->right) v2 = nodeConvConsts(&(*node)->right);

    if ((*node)->type == TYPE_OP && (*node)->left && (*node)->right && 
        (*node)->left->type == TYPE_CONST && (*node)->right->type == TYPE_CONST)
    {
        double left  = (*node)->left->data.elem;
        double right = (*node)->right->data.elem;
        double res   = 0;

        switch ((*node)->data.op)
        {
            case OP_ADD: res = left + right;     break;
            case OP_SUB: res = left - right;     break;
            case OP_MUL: res = left * right;     break;
            case OP_DEG: res = pow(left, right); break;
            case OP_DIV:
                         if (right == 0) 
                            return v1 || v2;
                         res = left / right;
                         break;
            default:     
                return v1 || v2;
        }
        Node_t* new_node = _NUM(res);
        new_node->parent = (*node)->parent;
        nodeDestruct(*node);
        *node = new_node;
        return true;
    }
    return v1 || v2;
}

bool nodeConvNeutral(Node_t** node)
{
    if (!*node) return false;

    bool v1 = nodeConvNeutral(&(*node)->left);
    bool v2 = nodeConvNeutral(&(*node)->right);

    if ((*node)->type == TYPE_OP && (*node)->left && (*node)->right)
    {
        if (checkMul1(node) || checkAdd0(node) || checkSub0(node) ||
            checkDeg1(node) || checkMul0(node) || checkDeg0(node))
            return true;
    }

    return v1 || v2;
}

int nodeConv(Node_t** node)
{   
    while (nodeConvConsts(node) || nodeConvNeutral(node)) {};
    return 0;
}


Node_t* nodeCount(Node_t* node)
{
    if (!node) return NULL;
    if (node->left)  node->left  = nodeCount(node->left);
    if (node->right) node->right = nodeCount(node->right);

    nodeConv(&node);
    if (node->type == TYPE_OP && node->data.op == OP_DIFF)
    {   
        Node_t* val = diff(node->left);
        val->parent = node->parent;
        nodeDestruct(node); 
        nodeConv(&val);
        return val;
    }
    return node;
}







bool isConst(const Node_t* node, double value)
{
    return node && node->type == TYPE_CONST && node->data.elem == value;
}

void replaceNode(Node_t** node, Node_t* new_node)
{
    new_node->parent = (*node)->parent;
    nodeDestruct(*node);
    *node = new_node;
}

void takeLeft(Node_t** node)
{
    Node_t* child = (*node)->left;
    (*node)->left = NULL;
    replaceNode(node, child);
}

void takeRight(Node_t** node)
{
    Node_t* child = (*node)->right;
    (*node)->right = NULL;
    replaceNode(node, child);
}

bool checkMul1(Node_t** node)
{
    if ((*node)->data.op != OP_MUL) return false;
    if (isConst((*node)->left, 1))  
    { 
        takeRight(node); 
        return true; 
    }
    if (isConst((*node)->right, 1)) 
    {  
        takeLeft(node);  
        return true; 
    }
    return false;
}

bool checkAdd0(Node_t** node)
{
    if ((*node)->data.op != OP_ADD) return false;
    if (isConst((*node)->left, 0))  
    { 
        takeRight(node); 
        return true; 
    }
    if (isConst((*node)->right, 0)) 
    { 
        takeLeft(node);  
        return true; 
    }
    return false;
}

bool checkSub0(Node_t** node)
{
    if ((*node)->data.op == OP_SUB && isConst((*node)->right, 0))
    {
        takeLeft(node);
        return true;
    }
    return false;
}

bool checkDeg1(Node_t** node)
{
    if ((*node)->data.op == OP_DEG && isConst((*node)->right, 1))
    {
        takeLeft(node);
        return true;
    }
    return false;
}

bool checkMul0(Node_t** node)
{
    if ((*node)->data.op == OP_MUL && (isConst((*node)->left, 0) || isConst((*node)->right, 0)))
    {
        replaceNode(node, _NUM(0));
        return true;
    }
    return false;
}

bool checkDeg0(Node_t** node)
{
    if ((*node)->data.op == OP_DEG && isConst((*node)->right, 0))
    {
        replaceNode(node, _NUM(1));
        return true;
    }
    return false;
}
