extern "C" long _InterlockedIncrement(long volatile* pAddend);
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_0000000140953530)(void* pMemory, int nFlags);
extern Free_0000000140953530 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, since it stands in for the hook
extern const char g_0000000141756F50[];   // 0x0000000141756F50

struct Extent_1410BFFD0
{
    unsigned int nWidth;                    // 0x00
    unsigned int nHeight;                   // 0x04
    unsigned int nDepth;                    // 0x08

    __forceinline unsigned int Volume() const { unsigned int n = nHeight; n = nDepth * n; return nWidth * n; }
};

// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
struct Block_1410C0580
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    char* pPayload;                         // 0x10
    unsigned int nSize;                     // 0x18
};
struct BlockObject_1410BFFD0
{
    virtual void Destroy(int nFlags);
};
struct Ref_1410C0580
{
    Block_1410C0580* pBlock;

    Ref_1410C0580() {}
    __forceinline Ref_1410C0580(Block_1410C0580* p) : pBlock(p)
    {
        if (pBlock)
            _InterlockedIncrement(&pBlock->nUses);
    }
    __forceinline ~Ref_1410C0580()
    {
        Block_1410C0580* const p = pBlock;
        if (p && _InterlockedDecrement(&p->nUses) == 0)
        {
            ((BlockObject_1410BFFD0*)p)->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};
struct Result_1410BFFD0
{
    void* p;
};
Result_1410BFFD0* sub_00000001410BFDF0(Result_1410BFFD0* pResult, Ref_1410C0580* pFrom, const Extent_1410BFFD0* pExtent, int nKind, int nFlags, void* pContext);   // 0x00000001410BFDF0
void sub_00000001410DB760(const unsigned char* pSrc, unsigned char* pDst, unsigned int nSize);   // 0x00000001410DB760

static __forceinline Block_1410C0580* MakeBlock(unsigned int nSize)
{
    const unsigned long long nBytes = nSize + 0x2F;
    Block_1410C0580* pBlock;
    if (g_0000000141DE7268)
        pBlock = (Block_1410C0580*)g_0000000141DE7268(nBytes, 8, 0);
    else
        pBlock = (Block_1410C0580*)sub_00000001407E2F70(nBytes, 8, 0);
    if (pBlock)
    {
        pBlock->nUses = 0;
        pBlock->nWeaks = 0;
        pBlock->pVtbl = g_0000000141756F50;
        pBlock->nSize = nSize;
        pBlock->pPayload = (char*)(((unsigned long long)pBlock + 0x2F) & ~0xFull);
    }
    return pBlock;
}

// Makes an image from pixels after sending them through the colour table: in place when nobody else holds them, else in a copy.
// 0x00000001410BFFD0
Result_1410BFFD0* sub_00000001410BFFD0(Result_1410BFFD0* pResult, Ref_1410C0580* pFrom, const Extent_1410BFFD0* pExtent, int nKind, long long nFlags, void* pContext)
{ const Extent_1410BFFD0*& l_pExtent = pExtent;
    const long nUses = pFrom->pBlock->nUses;
    unsigned int& nPixels = *(unsigned int*)&nFlags; nPixels = l_pExtent->Volume();
    if (nUses == 1)
    {
        sub_00000001410DB760((unsigned char*)pFrom->pBlock->pPayload, (unsigned char*)pFrom->pBlock->pPayload, nPixels * 4);
        sub_00000001410BFDF0(pResult, pFrom, l_pExtent, 4, nFlags, pContext);
        return pResult;
    }
    Block_1410C0580* const pBlock = MakeBlock(nPixels * 4);
    if (!pBlock)
    {
        pResult->p = nullptr;
        return pResult;
    }
    Ref_1410C0580 tCopy(pBlock);
    sub_00000001410DB760((unsigned char*)pFrom->pBlock->pPayload, (unsigned char*)pBlock->pPayload, l_pExtent->Volume() * 4);
    sub_00000001410BFDF0(pResult, &tCopy, l_pExtent, 4, nFlags, pContext);
    return pResult;
}
