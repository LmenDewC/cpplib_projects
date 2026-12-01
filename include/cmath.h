#ifndef CMATH_H
#define CMATH_H
inline int expon(int x, int n) {
    int result;
    asm volatile(
        "movl $1, %%eax\n\t"
        "movl $0, %%ecx\n\t"
        "lp:\n\t"
        "cmpl %%edx, %%ecx\n\t"
        "jge end\n\t"
        "imull %%ebx, %%eax\n\t"
        "incl %%ecx\n\t"
        "jmp lp\n\t"
        "end:\n\t"
        : "=a"(result)
        : "b"(x), "d"(n)
        : "ecx", "memory"
    );

    return result;
}
#endif