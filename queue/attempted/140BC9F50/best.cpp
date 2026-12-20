#include <stdlib.h>
#pragma intrinsic(_byteswap_ulong, _rotl)

struct Sha1_140BC9F50
{
    unsigned long long nLength;         // 0x00
    unsigned int aState[5];             // 0x08
};

// Runs the SHA-1 compression function over one 64-byte block.
// 0x0000000140BC9F50
void sub_0000000140BC9F50(Sha1_140BC9F50* pContext, const unsigned char* pBlock)
{
    unsigned int aW[80];
    {
        const unsigned char* p = pBlock;
        for (int i = 0; i < 16; ++i, p += 4)
            aW[i] = _byteswap_ulong(*(const unsigned int*)p);
    }
    for (unsigned int i = 16; i < 80; ++i)
        aW[i] = _rotl(aW[i - 3] ^ aW[i - 8] ^ aW[i - 14] ^ aW[i - 16], 1);

    unsigned int a = pContext->aState[0];
    unsigned int b = pContext->aState[1];
    unsigned int c = pContext->aState[2];
    unsigned int d = pContext->aState[3];
    unsigned int e = pContext->aState[4];

    for (int i = 0; i < 20; ++i)
    {
        unsigned int t = _rotl(a, 5) + ((b & (c ^ d)) ^ d) + e + aW[i] + 0x5A827999;
        e = d;
        d = c;
        c = _rotl(b, 30);
        b = a;
        a = t;
    }
    for (int i = 20; i < 40; ++i)
    {
        unsigned int t = _rotl(a, 5) + (b ^ c ^ d) + e + aW[i] + 0x6ED9EBA1;
        e = d;
        d = c;
        c = _rotl(b, 30);
        b = a;
        a = t;
    }
    for (int i = 40; i < 60; ++i)
    {
        unsigned int t = _rotl(a, 5) + ((b & c) | (d & (b | c))) + e + aW[i] + 0x8F1BBCDC;
        e = d;
        d = c;
        c = _rotl(b, 30);
        b = a;
        a = t;
    }
    for (int i = 60; i < 80; ++i)
    {
        unsigned int t = _rotl(a, 5) + (b ^ c ^ d) + e + aW[i] + 0xCA62C1D6;
        e = d;
        d = c;
        c = _rotl(b, 30);
        b = a;
        a = t;
    }

    pContext->aState[0] += a;
    pContext->aState[1] += b;
    pContext->aState[2] += c;
    pContext->aState[3] += d;
    pContext->aState[4] += e;
}
