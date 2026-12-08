#include "parse.h"



int main(int argc, char* argv[]) 
{
    Parse_t str;
    str.s = NULL;
    if (argc != 2) return -fprintf(stderr, "No file\n");

    char* arr = strRead(argv[1]);
    Node_t* node = getG(arr, &str);
    Dump(node);
    nodeDestruct(node);
}

