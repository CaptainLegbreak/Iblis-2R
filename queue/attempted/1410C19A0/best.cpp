extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70

extern const char g_0000000141756F50[];   // 0x0000000141756F50

// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
struct Block_1410C19A0
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    char* pPayload;                         // 0x10
    unsigned int nSize;                     // 0x18
};

struct Ref_1410C19A0
{
    Block_1410C19A0* pBlock;
};

struct Dims_1410C19A0
{
    int nWidth;                             // 0x00
    int nHeight;                            // 0x04
    int nDepth;                             // 0x08
};

// Expands 4-bit channels to 8 bits: makes a block of width*height*depth 32-bit pixels and fills it from the source's
// 16-bit pixels, each nibble n becoming n*0x11.
// 0x00000001410C19A0
Ref_1410C19A0* sub_00000001410C19A0(Ref_1410C19A0* pResult, const Ref_1410C19A0* pSource, const Dims_1410C19A0* pDims)
{
    unsigned int nSize = pDims->nWidth * (pDims->nDepth * pDims->nHeight) * 4;
    Block_1410C19A0* pBlock;
    if (g_0000000141DE7268)
        pBlock = (Block_1410C19A0*)g_0000000141DE7268(nSize + 0x2F, 8, 0);
    else
        pBlock = (Block_1410C19A0*)sub_00000001407E2F70(nSize + 0x2F, 8, 0);
    if (!pBlock)
    {
        pResult->pBlock = nullptr;
        return pResult;
    }
    pBlock->nUses = 0;
    pBlock->nWeaks = 0;
    pBlock->pVtbl = g_0000000141756F50;
    pBlock->nSize = nSize;
    pBlock->pPayload = (char*)(((unsigned long long)pBlock + 0x2F) & ~0xFull);
    _InterlockedIncrement(&pBlock->nUses);
    unsigned char* pOut = (unsigned char*)pBlock->pPayload;
    unsigned char* pEnd = pOut + nSize;
    const unsigned char* pIn = (const unsigned char*)pSource->pBlock->pPayload;
    for (; pOut < pEnd; pOut += 4, pIn += 2)
    {
        unsigned char nLow = pIn[0];
        unsigned char nHigh = pIn[1];
        unsigned char n0 = nLow & 0xF;
        unsigned char n1 = nLow >> 4;
        unsigned char n2 = nHigh & 0xF;
        unsigned char n3 = nHigh >> 4;
        pOut[0] = (unsigned char)(n0 << 4) | n0;
        pOut[1] = (unsigned char)(n1 << 4) | n1;
        pOut[2] = (unsigned char)(n2 << 4) | n2;
        pOut[3] = (unsigned char)(n3 << 4) | n3;
    }
    pResult->pBlock = pBlock;
    return pResult;
}
