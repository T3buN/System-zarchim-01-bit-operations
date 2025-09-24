/* ops.c -- Implementation of bit operations for МУИС-МТЭС 2024
 *
 * Implementations follow the specification in the exercise file.
 *
 * NOTES / constraints respected:
 *  - No division (/) or modulus (%) are used.
 *  - Bit operations use unsigned casts where shifts must be logical.
 *  - No globals, no structs/arrays (except local loop vars), no prints except p11.
 */

#include <stdio.h>
#include <limits.h>
#include "ops.h"

/* 1. least-significant bit (2^0 place) */
int p1(int n)
{
    return (int)((unsigned)n & 1u);
}

/* 2. most-significant bit (sign bit for 32-bit int) */
int p2(int n)
{
    return (int)(((unsigned)n >> 31) & 1u);
}

/* 3. k-th bit value (0-based) */
int p3(int n, int k)
{
    /* ensure k in 0..31 by masking (equivalent to k % 32 without / or %) */
    k &= 31;
    return (int)(((unsigned)n >> k) & 1u);
}

/* 4. set k-th bit to 1 */
int p4(int n, int k)
{
    k &= 31;
    return (int)((unsigned)n | (1u << k));
}

/* 5. flip k-th bit (xor) */
int p5(int n, int k)
{
    k &= 31;
    return (int)((unsigned)n ^ (1u << k));
}

/* 6. index of first (least significant) 1-bit; -1 if none */
int p6(int n)
{
    unsigned un = (unsigned)n;
    if (un == 0u) return -1;
    for (int i = 0; i < 32; ++i) {
        if ((un & (1u << i)) != 0u) return i;
    }
    return -1; /* unreachable for un != 0, but safe fallback */
}

/* 7. index of last (most significant) 1-bit; -1 if none */
int p7(int n)
{
    unsigned un = (unsigned)n;
    if (un == 0u) return -1;
    for (int i = 31; i >= 0; --i) {
        if ((un & (1u << i)) != 0u) return i;
    }
    return -1;
}

/* 8. count of trailing zeros (number of consecutive 0 bits from LSB side) */
/* If n == 0, return 32 (all bits zero) */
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

/* 9. count of leading zeros (number of consecutive 0 bits from MSB side) */
/* If n == 0, return 32 */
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

/* 10. bitwise NOT (invert all bits) */
int p10(int n)
{
    return ~n;
}

/* 11. print binary representation grouped by bytes (MSB first),
   with exactly one space between each byte and newline at end.
   Example for 13:
   00000000 00000000 00000000 00001101
*/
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

/* 12. circular right rotate by k positions (k may be any integer).
   Implemented using k & 31 (equivalent to k % 32 without / or %).
*/
int p12(int n, int k)
{
    unsigned un = (unsigned)n;
    unsigned uk = (unsigned)k & 31u;
    if (uk == 0u) return n;
    unsigned res = (un >> uk) | (un << (32u - uk));
    return (int)res;
}
