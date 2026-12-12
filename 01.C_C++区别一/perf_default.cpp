// Default-argument version. Compare with perf_explicit.cpp.
// Compile: g++ -S perf_default.cpp -o perf_default.s
int add(int a, int b = 10);

int add(int a, int b)
{
    return a + b;
}

int main()
{
    return add(1);   // the compiler fills in b = 10 at the call site
}
