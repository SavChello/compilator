#include "parse.h"

const char* dumpOperations(Operations data)
{   
    switch (data) 
    {
        case OP_ADD:    return PARSE_ADD;
        case OP_SUB:    return PARSE_SUB;
        case OP_DIV:    return PARSE_DIV;
        case OP_MUL:    return PARSE_MUL;
        case OP_SQRT:   return PARSE_SQRT;
        case OP_DIFF:   return PARSE_DIFF;
        case OP_DEG:    return PARSE_DEG;
        case OP_ASGN:   return PARSE_ASGN;
        case OP_IF:     return PARSE_IF;
        case OP_EQL:    return PARSE_EQL;
    //    case OP_GR_EQL: return "&gt;=";
    //    case OP_LS_EQL: return "&lt;=";  // HTML-сущности
    //    case OP_GREAT:  return "&gt;";
    //    case OP_LESS:   return "&lt;";
    }
}


void nodeDumpInit(Node_t* node, FILE* graph) 
{   
	nodeAssert(node);
    switch (node->type) 
    {
        case TYPE_OP:    NODE_PRINT(node, "TYPE_OP",    "%s",  optable[node->data.op].text, graph); break;
        case TYPE_CONST: NODE_PRINT(node, "TYPE_CONST", "%lg", node->data.elem, graph); break;
        case TYPE_VAR:   NODE_PRINT(node, "TYPE_VAR",   "%s",  node->data.var, graph); break;
    }

    if (node->left)  nodeDumpInit(node->left, graph);
    if (node->right) nodeDumpInit(node->right, graph);
}

void nodeDumpLink(Node_t* node, FILE* graph) 
{
	nodeAssert(node);
    if (node->left) 
    {
        fprintf(graph, "node%p -> node%p[color=\"#052C05\"];\n", (void*)node, (void*)node->left);
        nodeDumpLink(node->left, graph);
    }
    if (node->right) 
    {
        fprintf(graph, "node%p -> node%p[color=\"#052C05\"];\n", (void*)node, (void*)node->right);
        nodeDumpLink(node->right, graph);
    }
    
    return ;
}

void Dump(Node_t* node) 
{
	nodeAssert(node);
    FILE* graph = fopen("graph.dot", "w");
    fprintf(graph, "digraph G {\n");

    nodeDumpInit(node, graph);
    nodeDumpLink(node, graph);

    fprintf(graph, "}\n");
    fclose(graph);
    system("dot -Tpng graph.dot -o graph_dump.png");
}
