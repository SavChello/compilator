#include "parse.h"



int main(int argc, char* argv[]) 
{
    if (argc != 2) return -fprintf(stderr, "No file\n");
    Parse_t str = parseStrInit(argv[1]);

    Node_t* lexems = nodeLexems(&str);
    Node_t* ast_tree = getG(lexems);
    Dump(ast_tree);

  
    freeLexems(lexems);
    nodeDestruct(ast_tree);
}

