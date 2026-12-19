#include "compilator.h"



int main(int argc, char* argv[]) 
{
    if (argc != 4) return -fprintf(stderr, "No file\n");
    Parse_t str = parseStrInit(argv[1]);

    Node_t* lexems = nodeLexems(&str);
    if (!lexems) assert(0);
    
    Node_t* ast_tree = getG(lexems);
    RAM_t ram = astToAsm(ast_tree, argv[3]);
    Dump(ast_tree);
    nodeTextReturn(ast_tree, argv[2]);
  
    SPU spu;
    initSPU(&spu, argv[3]);
    byteCode(&spu);

    freeLexems(lexems);
    nodeDestruct(ast_tree);
    destructSPU(&spu);
}

