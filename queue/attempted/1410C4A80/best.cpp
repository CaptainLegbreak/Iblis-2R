extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70

extern const char g_0000000141756F50[];   // 0x0000000141756F50

// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
struct Block_1410C4A80
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    unsigned char* pPayload;                // 0x10
    unsigned int nSize;                     // 0x18
};

struct Ref_1410C4A80
{
    Block_1410C4A80* pBlock;
};

struct Dims_1410C4A80
{
    int nWidth;
    int nHeight;
    int nDepth;
};

// Expands a grey-plus-alpha image (two bytes a pixel) into a new four-byte-a-pixel block: the grey value fills
// red, green and blue, and alpha is kept. Returns a null reference when the block can't be allocated.
// 0x00000001410C4A80
Ref_1410C4A80* sub_00000001410C4A80(Ref_1410C4A80* pResult, const Ref_1410C4A80& tSource, const Dims_1410C4A80& tDims)
{
    unsigned int nPixels = tDims.nWidth * tDims.nHeight * tDims.nDepth;
    unsigned int nSize = nPixels * 4;
    Block_1410C4A80* pBlock;
    if (g_0000000141DE7268)
        pBlock = (Block_1410C4A80*)g_0000000141DE7268(nSize + 0x2F, 8, 0);
    else
        pBlock = (Block_1410C4A80*)sub_00000001407E2F70(nSize + 0x2F, 8, 0);
    if (!pBlock)
    {
        pResult->pBlock = nullptr;
        return pResult;
    }
    pBlock->nUses = 0;
    pBlock->nWeaks = 0;
    pBlock->pVtbl = g_0000000141756F50;
    pBlock->nSize = nSize;
    pBlock->pPayload = (unsigned char*)(((unsigned long long)pBlock + 0x2F) & ~0xFull);
    _InterlockedIncrement(&pBlock->nUses);
    const unsigned char* pSrc = tSource.pBlock->pPayload;
    unsigned char* pDst = pBlock->pPayload;
    for (unsigned int i = 0; i < nPixels; ++i)
    {
        unsigned char nGrey = pSrc[0];
        pDst[0] = nGrey;
        pDst[1] = nGrey;
        pDst[2] = nGrey;
        pDst[3] = pSrc[1];
        pSrc += 2;
        pDst += 4;
    }
    pResult->pBlock = pBlock;
    return pResult;
}
