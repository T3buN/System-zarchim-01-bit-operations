#include <stdio.h>
#include <limits.h>
#include "ops.h"

int p1(int n)
{
    return (int)((unsigned)n & 1u);
}

int p2(int n)
{
    return (int)(((unsigned)n >> 31) & 1u);
}

int p3(int n, int k)
{
    k &= 31;
    return (int)(((unsigned)n >> k) & 1u);
}

int p4(int n, int k)
{
    k &= 31;
    return (int)((unsigned)n | (1u << k));
}

int p5(int n, int k)
{
    k &= 31;
    return (int)((unsigned)n ^ (1u << k));
}

int p6(int n)
{
    unsigned un = (unsigned)n;
    if (un == 0u) return -1;
    for (int i = 0; i < 32; ++i) {
        if ((un & (1u << i)) != 0u) return i;
    }
    return -1; 
}

int p7(int n)
{
    unsigned un = (unsigned)n;
    if (un == 0u) return -1;
    for (int i = 31; i >= 0; --i) {
        if ((un & (1u << i)) != 0u) return i;
    }
    return -1;
}

int p8(int n)
{
    unsigned un = (unsigned)n;
    if (un == 0u) return 32;
    int count = 0;
    for (int i = 0; i < 32; ++i) {
        if ((un & (1u << i)) == 0u) ++count;
        else break;
    }
    return count;
}

int p9(int n)
{
    unsigned un = (unsigned)n;
    if (un == 0u) return 32;
    int highest = -1;
    for (int i = 31; i >= 0; --i) {
        if ((un & (1u << i)) != 0u) { highest = i; break; }
    }
    if (highest < 0) return 32;
    return 31 - highest;
}

int p10(int n)
{
    return ~n;
}

void p11(int n)
{
    unsigned un = (unsigned)n;
    for (int bit = 31; bit >= 0; --bit) {
        unsigned b = (un >> bit) & 1u;
        putchar(b ? '1' : '0');
        if ((bit % 8) == 0 && bit != 0) putchar(' ');
    }
    printf("\n"); 
}

int p12(int n, int k)
{
    unsigned un = (unsigned)n;
    unsigned uk = (unsigned)k & 31u;
    if (uk == 0u) return n;
    unsigned res = (un >> uk) | (un << (32u - uk));
    return (int)res;
}
