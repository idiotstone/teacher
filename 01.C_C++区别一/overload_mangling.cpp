// How does the C++ compiler tell overloaded functions apart? It encodes the parameter types into the symbol name (name mangling).
//
// Compile to an object file only (no linking, so main is not needed to run):
//   g++ -c overload_mangling.cpp -o overload_mangling.o
//
// List the symbols in the object file:
//   nm overload_mangling.o
//
// Translate the mangled names back into readable signatures:
//   nm overload_mangling.o | c++filt
// or:
//   nm -C overload_mangling.o
//
// Expected symbols with GCC / MinGW-w64 (Itanium ABI; the exact set of extra lines may differ):
//   _Z3addii        add(int, int)
//   _Z3addll        add(long, long)
//   _Z3adddd        add(double, double)
//   _Z3addiii       add(int, int, int)
//   _Z4showid       show(int, double)
//   _Z4showdi       show(double, int)
//   c_add           c_add(int, int)  -- extern "C", not mangled
//
// How to read _Z3addii:
//   _Z   prefix of a mangled C++ name
//   3add length of the function name (3) followed by the name itself
//   ii   parameter types: i = int, i = int
// Type codes: i = int, l = long, d = double, c = char, b = bool, f = float, P = pointer, R = reference.
//
// The return type is NOT part of the name of an ordinary function,
// which is why functions that differ only in return type cannot be overloaded.

// Different parameter types.
int add(int a, int b)
{
    return a + b;
}

long add(long a, long b)
{
    return a + b;
}

double add(double a, double b)
{
    return a + b;
}

// Different number of parameters.
int add(int a, int b, int c)
{
    return a + b + c;
}

// Same types, different order.
void show(int a, double b)
{
    (void)a;
    (void)b;
}

void show(double a, int b)
{
    (void)a;
    (void)b;
}

// extern "C": the compiler uses the plain C symbol name, with no name mangling.
// A function declared like this cannot be overloaded.
extern "C" int c_add(int a, int b)
{
    return a + b;
}

// Only here so the file can also be linked into an executable. nm does not need it:
// the functions above have external linkage, so their symbols are in the object file anyway.
int main()
{
    return 0;
}
