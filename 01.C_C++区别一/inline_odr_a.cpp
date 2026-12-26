// First source file: includes inline_odr.h, so it contains one definition of twice().
#include "inline_odr.h"

int a_call(int x)
{
    return twice(x);
}
