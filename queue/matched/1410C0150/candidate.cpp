extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

struct Extent_14104E930;
unsigned int sub_000000014104E930(int nFormat, const Extent_14104E930* pExtent);   // 0x000000014104E930
extern const char g_0000000141756F50[];   // 0x0000000141756F50

// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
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

void sub_00000001410DB2F0(const char* pFrom, char* pTo, int nKind, void* pSource);   // 0x00000001410DB2F0

// Makes a block for the payload size the helper reports, as 0x1410C0580 does, and copies the source block's payload
// into it (a null reference when the size is zero or the allocation fails).
// 0x00000001410C0150
Ref_1410C0580* sub_00000001410C0150(Ref_1410C0580* pResult, Ref_1410C0580* pFrom, void* pSource, void* pUnused, int nKind)
{
    unsigned int nSize = sub_000000014104E930(nKind, (const Extent_14104E930*)pSource);
    unsigned long long nBytes = (unsigned int)(nSize + 0x2F);
    if (nBytes)
    {
        Block_1410C0580* pBlock;
        if (g_0000000141DE7268)
            pBlock = (Block_1410C0580*)g_0000000141DE7268(nBytes, 8, 0);
        else
            pBlock = (Block_1410C0580*)sub_00000001407E2F70(nBytes, 8, 0);
        if (pBlock)
        {
            pBlock->nUses = 0;
            pBlock->nWeaks = 0;
            pBlock->nSize = nSize;
            pBlock->pVtbl = g_0000000141756F50;
            pBlock->pPayload = (char*)(((unsigned long long)pBlock + 0x2F) & ~0xFull);
            pResult->pBlock = pBlock;
            _InterlockedIncrement(&pBlock->nUses);
            if (pResult->pBlock)
                sub_00000001410DB2F0(pFrom->pBlock->pPayload, pResult->pBlock->pPayload, nKind, pSource);
            return pResult;
        }
    }
    pResult->pBlock = nullptr;
    return pResult;
}
