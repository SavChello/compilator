#include "parse.h"



int main() 
{
    char arr[256] = "";
    Parse_t str;
    str.s = NULL;

    scanf("%s", arr);
    Node_t* node = getG(arr, &str);
    Dump(node);
    nodeDestruct(node);
}

