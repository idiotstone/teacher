#!/bin/bash
# Usage: bash default_arg_perf.sh
# Experiment: does leaving out default arguments make compilation or the generated code better?
cd "$(dirname "$0")" || exit 1
# Keep the window open when the script ends (also on error) until a key is pressed.
trap 'echo; read -n 1 -s -r -p "Press any key to exit..."' EXIT
mkdir -p perf_tmp

echo "== 1. Generated assembly: default argument vs explicit argument =="
for opt in -O0 -O2; do
    g++ $opt -S perf_default.cpp  -o perf_tmp/default.s  || exit 1
    g++ $opt -S perf_explicit.cpp -o perf_tmp/explicit.s || exit 1
    # Ignore the .file / .ident lines, which only contain the source file name and compiler version.
    if diff <(grep -v -e '^[[:space:]]*\.file' -e '\.ident' perf_tmp/default.s) \
            <(grep -v -e '^[[:space:]]*\.file' -e '\.ident' perf_tmp/explicit.s) > /dev/null; then
        echo "$opt: assembly identical"
    else
        echo "$opt: assembly different"
    fi
done

echo
echo "== 2. Compile time: 20000 functions, each called once =="
N=20000

{
    for i in $(seq 1 $N); do echo "int f$i(int a, int b = 10);"; done
    echo "int main()"
    echo "{"
    echo "    int s = 0;"
    for i in $(seq 1 $N); do echo "    s += f$i(1);"; done
    echo "    return s;"
    echo "}"
} > perf_tmp/gen_default.cpp

{
    for i in $(seq 1 $N); do echo "int f$i(int a, int b);"; done
    echo "int main()"
    echo "{"
    echo "    int s = 0;"
    for i in $(seq 1 $N); do echo "    s += f$i(1, 10);"; done
    echo "    return s;"
    echo "}"
} > perf_tmp/gen_explicit.cpp

TIMEFORMAT='%R s'
for name in default explicit; do
    for run in 1 2 3; do
        echo -n "$name run $run: "
        { time g++ -fsyntax-only perf_tmp/gen_$name.cpp; } 2>&1
    done
done

rm -rf perf_tmp
