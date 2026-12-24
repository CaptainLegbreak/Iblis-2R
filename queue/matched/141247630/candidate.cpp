// A hash context's Finish: pads the message to 56 bytes, adds its bit count big-endian and writes the digest.
#include <stdlib.h>
typedef unsigned long long size_t;

struct HashContext_141247540
{
    unsigned long long nBits;               // 0x00
    unsigned int aState[5];                 // 0x08
    unsigned char aBlock[64];               // 0x1C

    void Update(const void* pInput, size_t nLength);   // 0x0000000141247540
    void Finish(unsigned int* pDigest);
};

extern const unsigned char g_aHashPadding_1415EB2D0[64];   // 0x00000001415EB2D0

inline unsigned int SwapBytes32(unsigned int n)
{
    return (n << 24) | ((n & 0xFF00) << 8) | ((n >> 8) & 0xFF00) | (n >> 24);
}

inline unsigned long long SwapBytes64(unsigned long long n)
{
    return (static_cast<unsigned long long>(SwapBytes32(static_cast<unsigned int>(n))) << 32)
         | SwapBytes32(static_cast<unsigned int>(n >> 32));
}

// 0x0000000141247630
void HashContext_141247540::Finish(unsigned int* pDigest)
{
    unsigned char aLength[8];
    *reinterpret_cast<unsigned long long*>(aLength) = SwapBytes64(nBits);
    Update(g_aHashPadding_1415EB2D0, ((119 - (nBits >> 3)) & 63) + 1);
    Update(aLength, 8);
    for (int i = 0; i < 5; ++i)
        pDigest[i] = _byteswap_ulong(aState[i]);
}
