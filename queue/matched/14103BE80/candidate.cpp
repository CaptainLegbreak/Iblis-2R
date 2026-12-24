extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

struct Extent_140FCA660;
unsigned int sub_0000000140FCA660(int nFormat, const Extent_140FCA660* pExtent);   // 0x0000000140FCA660
extern const char g_0000000141669E28[];   // 0x0000000141669E28

// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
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

void sub_0000000141057020(const char* pFrom, char* pTo, int nKind, void* pSource);   // 0x0000000141057020

// Makes a block for the payload size the helper reports, as 0x14103C2B0 does, and copies the source block's payload
// into it (a null reference when the size is zero or the allocation fails).
// 0x000000014103BE80
Ref_14103C2B0* sub_000000014103BE80(Ref_14103C2B0* pResult, Ref_14103C2B0* pFrom, void* pSource, void* pUnused, int nKind)
{
    unsigned int nSize = sub_0000000140FCA660(nKind, (const Extent_140FCA660*)pSource);
    unsigned long long nBytes = (unsigned int)(nSize + 0x2F);
    if (nBytes)
    {
        Block_14103C2B0* pBlock;
        if (g_0000000141CF8060)
            pBlock = (Block_14103C2B0*)g_0000000141CF8060(nBytes, 8, 0);
        else
            pBlock = (Block_14103C2B0*)sub_0000000140771E50(nBytes, 8, 0);
        if (pBlock)
        {
            pBlock->nUses = 0;
            pBlock->nWeaks = 0;
            pBlock->nSize = nSize;
            pBlock->pVtbl = g_0000000141669E28;
            pBlock->pPayload = (char*)(((unsigned long long)pBlock + 0x2F) & ~0xFull);
            pResult->pBlock = pBlock;
            _InterlockedIncrement(&pBlock->nUses);
            if (pResult->pBlock)
                sub_0000000141057020(pFrom->pBlock->pPayload, pResult->pBlock->pPayload, nKind, pSource);
            return pResult;
        }
    }
    pResult->pBlock = nullptr;
    return pResult;
}
