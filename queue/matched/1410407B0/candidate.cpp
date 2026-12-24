extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
extern const char g_0000000141669E28[];   // 0x0000000141669E28

// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
struct Block_14103C2B0
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    unsigned char* pPayload;                // 0x10
    unsigned int nSize;                     // 0x18
};

struct Ref_14103C2B0
{
    Block_14103C2B0* pBlock;
};

struct Size_1410407B0
{
    unsigned int aSize[3];                  // 0x00: width, height, depth

    __forceinline unsigned int Product() const
    {
        unsigned int nProduct = aSize[0];
        for (int i = 1; i < 3; ++i)
            nProduct *= aSize[i];
        return nProduct;
    }
};

// Expands grey and alpha pixels to four bytes each, in a new block (a null reference when the allocation fails).
// 0x00000001410407B0
Ref_14103C2B0* sub_00000001410407B0(Ref_14103C2B0* pResult, const Ref_14103C2B0* pFrom, const Size_1410407B0* pSize)
{
    const unsigned int nSize = pSize->Product() * 4;
    const unsigned int nBytes = nSize + 0x2F;
    Block_14103C2B0* pBlock;
    if (g_0000000141CF8060)
        pBlock = (Block_14103C2B0*)g_0000000141CF8060(nBytes, 8, 0);
    else
        pBlock = (Block_14103C2B0*)sub_0000000140771E50(nBytes, 8, 0);
    if (!pBlock)
    {
        pResult->pBlock = nullptr;
        return pResult;
    }
    pBlock->nUses = 0;
    pBlock->nWeaks = 0;
    pBlock->nSize = nSize;
    pBlock->pVtbl = g_0000000141669E28;
    pBlock->pPayload = (unsigned char*)(((unsigned long long)pBlock + 0x2F) & ~0xFull);
    _InterlockedIncrement(&pBlock->nUses);
    const unsigned char* pSource = pFrom->pBlock->pPayload;
    unsigned char* pDest = pBlock->pPayload;
    const unsigned char* pEnd = pDest + nSize;
    while (pDest < pEnd)
    {
        const unsigned char nGrey = *pSource++;
        pDest[0] = nGrey;
        pDest[1] = nGrey;
        pDest[2] = nGrey;
        pDest[3] = *pSource++;
        pDest += 4;
    }
    pResult->pBlock = pBlock;
    return pResult;
}
