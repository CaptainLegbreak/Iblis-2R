// Makes a 32-bit image block of the given size and converts the source block's pixels into it; returns a reference
// to the new block (null when the allocation fails).
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
extern const char g_0000000141756F50[];   // 0x0000000141756F50
struct Block_1410C0580
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    char* pPayload;                         // 0x10
    unsigned int nSize;                     // 0x18
};
struct Ref_1410C0580
{
    Block_1410C0580* pBlock;
};
struct Extent_1410C2440
{
    int nWidth;                             // 0x00
    int nHeight;                            // 0x04
    int nDepth;                             // 0x08
};

void sub_000000014107D3D0(const char* pSource, void* pUnused, char* pDest, void* pUnused2, int nCount);   // 0x000000014107D3D0

// Makes a block of sixteen bytes per element of the extent (four floats each) and converts the source block's
// elements into it (a null reference when the allocation fails).
// 0x00000001410C2440
Ref_1410C0580* sub_00000001410C2440(Ref_1410C0580* pResult, const Ref_1410C0580* pSource, const Extent_1410C2440* pExtent)
{
    int nCount = pExtent->nWidth * (pExtent->nHeight * pExtent->nDepth);
    unsigned int nSize = nCount * 16;
    Block_1410C0580* pBlock;
    if (g_0000000141DE7268)
        pBlock = (Block_1410C0580*)g_0000000141DE7268(nSize + 0x2F, 8, 0);
    else
        pBlock = (Block_1410C0580*)sub_00000001407E2F70(nSize + 0x2F, 8, 0);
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
    pResult->pBlock = pBlock;
    _InterlockedIncrement(&pBlock->nUses);
    if (pResult->pBlock)
        sub_000000014107D3D0(pSource->pBlock->pPayload, nullptr, pResult->pBlock->pPayload, nullptr, nCount * 4);
    return pResult;
}
