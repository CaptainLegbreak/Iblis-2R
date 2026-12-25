#include <stdlib.h>
extern unsigned char g_0000000141C382F0[8];   // 0x0000000141C382F0
extern int g_0000000141DCE2C0;   // 0x0000000141DCE2C0
extern unsigned int g_0000000141DCE2C4[];   // 0x0000000141DCE2C4


static __forceinline unsigned int Load_141322280(const unsigned char* p)
{
    return ((((((unsigned int)p[3] << 8) | p[2]) << 8) | p[1]) << 8) | p[0];
}
static __forceinline void Store_141322280(unsigned char* p, unsigned int nValue)
{
    p[3] = (unsigned char)(nValue >> 24);
    p[2] = (unsigned char)(nValue >> 16);
    p[1] = (unsigned char)(nValue >> 8);
    p[0] = (unsigned char)nValue;
}

// Encrypts the eight bytes at 0x141C382F0 with RC5 (32-bit words) and the key table at 0x141DCE2C4 into the buffer.
// 0x0000000141322280
int sub_0000000141322280(void* pUnused, unsigned char* pOut)
{
    unsigned int nA = Load_141322280(g_0000000141C382F0) + g_0000000141DCE2C4[0];
    unsigned int nB = Load_141322280(g_0000000141C382F0 + 4) + g_0000000141DCE2C4[1];
    const unsigned int* pKey = g_0000000141DCE2C4 + 2;
    const int nRounds = g_0000000141DCE2C0;
    const int nOdd = nRounds & 1;
    // non-original: an empty loop, no code is left of it, so that the compiler tests the parity on its own
    for (int nOnce = 1; nOnce < 2; ++nOnce) {}
    if (nRounds > 0)
    {
        if (nOdd == 0)
        {
            const unsigned int* pNext = pKey + 2;
            for (int i = 0; i < nRounds; i += 2)
            {
                                nA = _rotl(nA ^ nB, nB & 31) + pNext[-2];
                nB = _rotl(nB ^ nA, nA & 31) + pNext[-1];
                pNext += 2;
                nA = _rotl(nA ^ nB, nB & 31) + pNext[-2];
                nB = _rotl(nB ^ nA, nA & 31) + pNext[-1];
                pNext += 2;
            }
        }
        else
        {
            for (int i = 0; i < nRounds; ++i)
            {
                                nA = _rotl(nA ^ nB, nB & 31) + *pKey++;
                nB = _rotl(nB ^ nA, nA & 31) + *pKey++;

            }
        }
    }
    Store_141322280(pOut, nA);
    Store_141322280(pOut + 4, nB);
    return 0;
}
