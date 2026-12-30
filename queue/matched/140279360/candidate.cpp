#include <cstring>
#include <stdlib.h>

struct HashState_140B4FFA0
{
    unsigned long long nBits;               // 0x00
    unsigned int aHash[5];                  // 0x08
    unsigned int nBuffered;                 // 0x1C
    unsigned char aBlock[64];               // 0x20
};
void sub_0000000140B4FBB0(HashState_140B4FFA0* pState, const unsigned char* pBlock);   // 0x0000000140B4FBB0

inline void Start(HashState_140B4FFA0* pState)
{
    pState->aHash[0] = 0x67452301;
    pState->aHash[1] = 0xEFCDAB89;
    pState->aHash[2] = 0x98BADCFE;
    pState->aHash[3] = 0x10325476;
    pState->aHash[4] = 0xC3D2E1F0;
    pState->nBuffered = 0;
    pState->nBits = 0;
}
inline unsigned int Min(unsigned long long a, unsigned int b) { return a < b ? static_cast<unsigned int>(a) : b; }
inline void Feed(HashState_140B4FFA0* pState, const unsigned char* pData, unsigned long long nSize)
{
    while (nSize)
    {
        if (pState->nBuffered == 0 && nSize >= 64)
        {
            sub_0000000140B4FBB0(pState, pData);
            pState->nBits += 512;
            pData += 64;
            nSize -= 64;
        }
        else
        {
            unsigned int nRoom = 64 - pState->nBuffered;
            unsigned int nTake = (unsigned int)(nRoom > nSize ? nSize : nRoom);
            memcpy(pState->aBlock + pState->nBuffered, pData, nTake);
            pState->nBuffered += (unsigned int)nTake;
            pData += nTake;
            nSize -= nTake;
            if (pState->nBuffered == 64)
            {
                sub_0000000140B4FBB0(pState, pState->aBlock);
                pState->nBits += 512;
                pState->nBuffered = 0;
            }
        }
    }
}
inline void Store(unsigned char* p, unsigned int n) { n = _byteswap_ulong(n); memcpy(p, &n, sizeof(n)); }
inline void Finish(HashState_140B4FFA0* pState, unsigned char* pOut)
{
    pState->nBits += pState->nBuffered * 8;
    pState->aBlock[pState->nBuffered] = 0x80;
    ++pState->nBuffered;
    if (pState->nBuffered > 56)
    {
        while (pState->nBuffered < 64)
        {
            pState->aBlock[pState->nBuffered] = 0;
            ++pState->nBuffered;
        }
        sub_0000000140B4FBB0(pState, pState->aBlock);
        pState->nBuffered = 0;
    }
    while (pState->nBuffered < 56)
    {
        pState->aBlock[pState->nBuffered] = 0;
        ++pState->nBuffered;
    }
    *reinterpret_cast<unsigned long long*>(pState->aBlock + 56) = _byteswap_uint64(pState->nBits);
    sub_0000000140B4FBB0(pState, pState->aBlock);
    for (int i = 0; i < 5; ++i)
        *reinterpret_cast<unsigned int*>(pOut + i * 4) = _byteswap_ulong(pState->aHash[i]);
}

// A 32-bit hash of an 8-byte value: the first word of its SHA-1.
// 0x0000000140279360
int sub_0000000140279360(unsigned long long nValue)
{
    HashState_140B4FFA0 tState;
    Start(&tState);
    Feed(&tState, reinterpret_cast<const unsigned char*>(&nValue), sizeof(nValue));
    unsigned char aHash[20];
    Finish(&tState, aHash);
    return static_cast<int>(aHash[0] | static_cast<unsigned int>(aHash[1]) << 8 | static_cast<unsigned int>(aHash[2]) << 16 | static_cast<unsigned int>(aHash[3]) << 24);
}
