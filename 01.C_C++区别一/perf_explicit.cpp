// Explicit-argument version (no default value). Compare with perf_default.cpp.
// Compile: g++ -S perf_explicit.cpp -o perf_explicit.s
int add(int a, int b);

int add(int a, int b)
{
    return a + b;
}

int main()
{
    return add(1, 10);   // the caller writes b = 10 by hand
}
