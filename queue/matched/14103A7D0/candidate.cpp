// Converts an image block into the result's format: the channel conversion is done in place when the source block is not
// shared, else in a new block of the same size.
extern "C" long _InterlockedIncrement(long volatile* pAddend);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern const char g_0000000141669E28[];   // 0x0000000141669E28
// Maps pixels through a 256-entry table: the first three bytes of each 4-byte pixel go through the table, the fourth
// (alpha) is copied as is.
extern unsigned char g_0000000141D200D0[256];   // 0x0000000141D200D0

// 0x0000000141057490
static __declspec(noinline) void sub_0000000141057490(const unsigned char* pSrc, unsigned char* pDst, unsigned int nSize)
{
    unsigned char* pEnd = pDst + nSize;
    for (unsigned char* p = pDst; p < pEnd; p += 4)
    {
        const unsigned char* s = pSrc + (p - pDst);
        p[0] = g_0000000141D200D0[s[0]];
        p[1] = g_0000000141D200D0[s[1]];
        p[2] = g_0000000141D200D0[s[2]];
        p[3] = s[3];
    }
}


// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
struct Block_14103A370
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    unsigned char* pPayload;                // 0x10
    unsigned int nSize;                     // 0x18
};

struct Ref_14103A370
{
    Block_14103A370* pBlock;
};

struct Dims_14103A370
{
    int aSize[3];    // 0x00

    int At(int i) const { return aSize[i]; }
    int Count() const { int n = aSize[0]; for (int i = 0; i < 2; ++i) n *= aSize[2 - i]; return n; }
};

Ref_14103A370* sub_000000014103A650(Ref_14103A370* pResult, const Ref_14103A370& rSource, const Dims_14103A370* pDims, int nPixelBytes, int nArg5, void* pArg6);   // 0x000000014103A650
// iblis: differs its own body never reads the pixel size and the two values after it, but this caller sets them

inline Block_14103A370* Alloc_14103A370(unsigned int nSize)
{
    return (Block_14103A370*)(g_0000000141CF8060 ? g_0000000141CF8060(nSize + 0x2F, 8, 0) : sub_0000000140771E50(nSize + 0x2F, 8, 0));
}
inline Block_14103A370* Init_14103A370(Block_14103A370* pBlock, unsigned int nSize)
{
    pBlock->nRefs = 0;
    pBlock->nWeaks = 0;
    pBlock->nSize = nSize;
    *(const void**)pBlock = g_0000000141669E28;
    pBlock->pPayload = (unsigned char*)(((unsigned long long)pBlock + 0x2F) & ~0xFull);
    return pBlock;
}

// 0x000000014103A7D0
Ref_14103A370* sub_000000014103A7D0(Ref_14103A370* pResult, const Ref_14103A370& rSource, const Dims_14103A370* pDims, void* pUnused, int nArg5, void* pArg6)
{
    const long nRefs = rSource.pBlock->nRefs;
    if (nRefs == 1)
    {
        sub_0000000141057490(rSource.pBlock->pPayload, rSource.pBlock->pPayload, (unsigned int)(pDims->Count() * sizeof(float)));
        sub_000000014103A650(pResult, rSource, pDims, 4, nArg5, pArg6);
        return pResult;
    }
    // non-original: a lambda around the code; the original probably inlined a helper here
    return [&]() -> Ref_14103A370*
    {
    const unsigned int nSize = pDims->Count() * 4;
    Block_14103A370* pBlock = Alloc_14103A370(nSize);
    if (!pBlock)
    {
        pResult->pBlock = nullptr;
        return pResult;
    }
    {
        Init_14103A370(pBlock, nSize);
        Ref_14103A370 tNew;
        tNew.pBlock = pBlock;
        _InterlockedIncrement(&pBlock->nRefs);
        sub_0000000141057490(rSource.pBlock->pPayload, pBlock->pPayload, pDims->Count() * 4);
        sub_000000014103A650(pResult, tNew, pDims, 4, nArg5, pArg6);
        if (_InterlockedExchangeAdd(&pBlock->nRefs, -1) == 1)
        {
            pBlock->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pBlock, 0);
            else
                sub_0000000140771F10(pBlock, 0);
        }
    }
    return pResult;
    }();
}
