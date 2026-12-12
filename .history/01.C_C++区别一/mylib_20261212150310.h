// Header shared by C and C++ code.
// The C compiler does not know extern "C", so it is guarded by __cplusplus.
#ifndef MYLIB_H
#define MYLIB_H

// #ifdef __cplusplus
// extern "C" {
// #endif

int add(int a, int b);

// #ifdef __cplusplus
// }
// #endif

#endif
