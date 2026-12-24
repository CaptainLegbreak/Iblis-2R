// Makes a 32-bit image block of the given size and converts the source block's pixels into it; returns a reference
// to the new block (null when the allocation fails).
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
extern const char g_0000000141669E28[];   // 0x0000000141669E28
struct Block_14103C2B0
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    char* pPayload;                         // 0x10
    unsigned int nSize;                     // 0x18
};
struct Ref_14103C2B0
{
    Block_14103C2B0* pBlock;
};
struct Extent_14103E170
{
    int nWidth;                             // 0x00
    int nHeight;                            // 0x04
    int nDepth;                             // 0x08
};

void sub_0000000140FF9100(const char* pSource, void* pUnused, char* pDest, void* pUnused2, int nCount);   // 0x0000000140FF9100

// Makes a block of sixteen bytes per element of the extent (four floats each) and converts the source block's
// elements into it (a null reference when the allocation fails).
// 0x000000014103E170
Ref_14103C2B0* sub_000000014103E170(Ref_14103C2B0* pResult, const Ref_14103C2B0* pSource, const Extent_14103E170* pExtent)
{
    int nCount = pExtent->nWidth * (pExtent->nHeight * pExtent->nDepth);
    unsigned int nSize = nCount * 16;
    Block_14103C2B0* pBlock;
    if (g_0000000141CF8060)
        pBlock = (Block_14103C2B0*)g_0000000141CF8060(nSize + 0x2F, 8, 0);
    else
        pBlock = (Block_14103C2B0*)sub_0000000140771E50(nSize + 0x2F, 8, 0);
    if (!pBlock)
    {
        pResult->pBlock = nullptr;
        return pResult;
    }
    pBlock->nUses = 0;
    pBlock->nWeaks = 0;
    pBlock->pVtbl = g_0000000141669E28;
    pBlock->nSize = nSize;
    pBlock->pPayload = (char*)(((unsigned long long)pBlock + 0x2F) & ~0xFull);
    pResult->pBlock = pBlock;
    _InterlockedIncrement(&pBlock->nUses);
    if (pResult->pBlock)
        sub_0000000140FF9100(pSource->pBlock->pPayload, nullptr, pResult->pBlock->pPayload, nullptr, nCount * 4);
    return pResult;
}
