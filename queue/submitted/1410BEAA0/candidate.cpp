// Converts an image block into the result's format: the channel conversion is done in place when the source block is not
// shared, else in a new block of the same size.
extern "C" long _InterlockedIncrement(long volatile* pAddend);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern const char g_0000000141756F50[];   // 0x0000000141756F50
// Maps pixels through a 256-entry table: the first three bytes of each 4-byte pixel go through the table, the fourth
// (alpha) is copied as is.
extern unsigned char g_0000000141E0F400[256];   // 0x0000000141E0F400

// 0x00000001410DB760
static __declspec(noinline) void sub_00000001410DB760(const unsigned char* pSrc, unsigned char* pDst, unsigned int nSize)
{
    unsigned char* pEnd = pDst + nSize;
    for (unsigned char* p = pDst; p < pEnd; p += 4)
    {
        const unsigned char* s = pSrc + (p - pDst);
        p[0] = g_0000000141E0F400[s[0]];
        p[1] = g_0000000141E0F400[s[1]];
        p[2] = g_0000000141E0F400[s[2]];
        p[3] = s[3];
    }
}


// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
struct Block_1410BE640
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    unsigned char* pPayload;                // 0x10
    unsigned int nSize;                     // 0x18
};

struct Ref_1410BE640
{
    Block_1410BE640* pBlock;
};

struct Dims_1410BE640
{
    int aSize[3];    // 0x00

    int At(int i) const { return aSize[i]; }
    int Count() const { int n = aSize[0]; for (int i = 0; i < 2; ++i) n *= aSize[2 - i]; return n; }
};

Ref_1410BE640* sub_00000001410BE920(Ref_1410BE640* pResult, const Ref_1410BE640& rSource, const Dims_1410BE640* pDims, int nPixelBytes, int nArg5, void* pArg6);   // 0x00000001410BE920
// iblis: differs its own body never reads the pixel size and the two values after it, but this caller sets them

inline Block_1410BE640* Alloc_1410BE640(unsigned int nSize)
{
    return (Block_1410BE640*)(g_0000000141DE7268 ? g_0000000141DE7268(nSize + 0x2F, 8, 0) : sub_00000001407E2F70(nSize + 0x2F, 8, 0));
}
inline Block_1410BE640* Init_1410BE640(Block_1410BE640* pBlock, unsigned int nSize)
{
    pBlock->nRefs = 0;
    pBlock->nWeaks = 0;
    pBlock->nSize = nSize;
    *(const void**)pBlock = g_0000000141756F50;
    pBlock->pPayload = (unsigned char*)(((unsigned long long)pBlock + 0x2F) & ~0xFull);
    return pBlock;
}

// 0x00000001410BEAA0
Ref_1410BE640* sub_00000001410BEAA0(Ref_1410BE640* pResult, const Ref_1410BE640& rSource, const Dims_1410BE640* pDims, void* pUnused, int nArg5, void* pArg6)
{
    const long nRefs = rSource.pBlock->nRefs;
    if (nRefs == 1)
    {
        sub_00000001410DB760(rSource.pBlock->pPayload, rSource.pBlock->pPayload, (unsigned int)(pDims->Count() * sizeof(float)));
        sub_00000001410BE920(pResult, rSource, pDims, 4, nArg5, pArg6);
        return pResult;
    }
    // non-original: a lambda around the code; the original probably inlined a helper here
    return [&]() -> Ref_1410BE640*
    {
    const unsigned int nSize = pDims->Count() * 4;
    Block_1410BE640* pBlock = Alloc_1410BE640(nSize);
    if (!pBlock)
    {
        pResult->pBlock = nullptr;
        return pResult;
    }
    {
        Init_1410BE640(pBlock, nSize);
        Ref_1410BE640 tNew;
        tNew.pBlock = pBlock;
        _InterlockedIncrement(&pBlock->nRefs);
        sub_00000001410DB760(rSource.pBlock->pPayload, pBlock->pPayload, pDims->Count() * 4);
        sub_00000001410BE920(pResult, tNew, pDims, 4, nArg5, pArg6);
        if (_InterlockedExchangeAdd(&pBlock->nRefs, -1) == 1)
        {
            pBlock->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pBlock, 0);
            else
                sub_00000001407E3030(pBlock, 0);
        }
    }
    return pResult;
    }();
}
