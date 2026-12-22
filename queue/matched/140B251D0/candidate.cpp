#include "D2R/Allocator.h"
// Creates a SHA-1 context with a zeroed block buffer of nBlockSize + 4 bytes and the standard initial state.
extern "C" void* __cdecl memset(void* pDest, int nValue, size_t nSize);
#pragma intrinsic(memset)

struct Sha1_140B251D0
{
    unsigned int nBlockSize;        // 0x00
    unsigned int nDigestSize;       // 0x04
    unsigned int nUsed;             // 0x08
    unsigned int nBufferSize;       // 0x0C
    unsigned char* pBuffer;         // 0x10
    unsigned long long nLength;     // 0x18
    unsigned int aState[5];         // 0x20
    char aRest[0x78 - 0x34];        // 0x34
};

inline void* Allocate_140B251D0(size_t nSize)
{
    IAllocator* pAllocator = GetAllocator();
    if (!nSize)
        nSize = 1;
    return pAllocator->Allocate(nSize, 16);
}

// 0x0000000140B251D0
// non-original: __restrict, gives the original's order of loads and stores
void sub_0000000140B251D0(Sha1_140B251D0** __restrict ppContext, unsigned int nBlockSize, unsigned int nDigestSize)
{
    struct W_pContext_1 { Sha1_140B251D0* v; }; W_pContext_1 w_pContext; w_pContext.v = (Sha1_140B251D0*)Allocate_140B251D0(sizeof(Sha1_140B251D0)); Sha1_140B251D0*& pContext = w_pContext.v;
    pContext->nBlockSize = nBlockSize;
    *ppContext = pContext;
    pContext->nDigestSize = nDigestSize;
    pContext->nUsed = 0;
    pContext->nBufferSize = nBlockSize + 4;
    unsigned char* pBuffer = (unsigned char*)Allocate_140B251D0(nBlockSize + 4);
    pContext = *ppContext;
    pContext->pBuffer = pBuffer;
    memset(pBuffer, 0, pContext->nBufferSize);
    pContext->nLength = 0;
    pContext->aState[0] = 0x67452301;
    pContext->aState[1] = 0xEFCDAB89;
    pContext->aState[2] = 0x98BADCFE;
    pContext->aState[3] = 0x10325476;
    pContext->aState[4] = 0xC3D2E1F0;
}
