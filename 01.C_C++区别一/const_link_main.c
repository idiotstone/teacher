// Uses the global const variable that is defined in another file (const_link_def.c).
//
// As C (links and runs, prints "limit = 100"):
//   gcc const_link_main.c const_link_def.c -o const_link_demo
//
// As C++ (link error: undefined reference to limit):
//   g++ -x c++ const_link_main.c const_link_def.c -o const_link_demo
//
// As C++ with extern const in the definition (links and runs):
//   g++ -x c++ -DUSE_EXTERN_CONST const_link_main.c const_link_def.c -o const_link_demo
#include <stdio.h>

extern const int limit;

int main(void)
{
    printf("limit = %d\n", limit);
    return 0;
}
