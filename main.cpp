#include "parse.h"



int main(int argc, char* argv[]) 
{
    if (argc != 3) return -fprintf(stderr, "No file\n");
    Parse_t str = parseStrInit(argv[1]);

    Node_t* lexems = nodeLexems(&str);
    Node_t* ast_tree = getG(lexems);
    Dump(ast_tree);
    nodeTextReturn(ast_tree, argv[2]);
  
    freeLexems(lexems);
    nodeDestruct(ast_tree);
}

