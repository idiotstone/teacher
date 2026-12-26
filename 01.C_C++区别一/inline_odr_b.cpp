// Second source file: includes inline_odr.h too, so it contains a second definition of twice().
#include "inline_odr.h"

int b_call(int x)
{
    return twice(x);
}
