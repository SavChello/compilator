#include "compilator.h"



void nodeDumpInit(Node_t* node, FILE* graph) 
{   
	nodeAssert(node);
    switch (node->type) 
    {
        case TYPE_OP:  
            switch (node->data.op)
            {
                case OP_GR_EQL:   NODE_PRINT(node, "TYPE_OP", "%s", "&gt;=",  graph); break; // HTML-сущности
                case OP_LS_EQL:   NODE_PRINT(node, "TYPE_OP", "%s", "&lt;=",  graph); break; 
                case OP_GREAT:    NODE_PRINT(node, "TYPE_OP", "%s", "&gt;",   graph); break;
                case OP_LESS:     NODE_PRINT(node, "TYPE_OP", "%s", "&lt;",   graph); break;
                case OP_L_FIG_BR: NODE_PRINT(node, "TYPE_OP", "%s", "&#123;", graph); break;
                case OP_R_FIG_BR: NODE_PRINT(node, "TYPE_OP", "%s", "&#125;", graph); break;
                default:          NODE_PRINT(node, "TYPE_OP", "%s", optable[node->data.op].text, graph); break;
            }   break;
        case TYPE_CONST:          NODE_PRINT(node, "TYPE_CONST", "%lg", node->data.elem, graph); break;
        case TYPE_VAR:            NODE_PRINT(node, "TYPE_VAR",   "%s",  node->data.var,  graph); break;
    }

    if (node->left)  nodeDumpInit(node->left,  graph);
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
    if (!graph) return ;
    
    fprintf(graph, "digraph G {\n");

    nodeDumpInit(node, graph);
    nodeDumpLink(node, graph);

    fprintf(graph, "}\n");
    fclose(graph);
    system("dot -Tpng graph.dot -o graph_dump.png");
}

