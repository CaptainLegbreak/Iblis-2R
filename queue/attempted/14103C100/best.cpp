
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
template<class T> __forceinline T LoadB(const T& r) { _ReadWriteBarrier(); const T n = r; _ReadWriteBarrier(); return n; }
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
__declspec(noalias) void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
__declspec(noalias) void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern const char g_0000000141669E28[];   // 0x0000000141669E28

struct BlockVtbl_14103C100
{
    void (*pfnDestroy)(void* pThis, int nFlags);
};

// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
struct Block_14103C2B0
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    char* pPayload;                         // 0x10
    unsigned int nSize;                     // 0x18
};

struct Ref_14103C2B0;
__declspec(noalias) void sub_00000001405AD780(Ref_14103C2B0* pRef, Block_14103C2B0* pShared);   // 0x00000001405AD780

struct Ref_14103C2B0
{
    Block_14103C2B0* pBlock;

    __forceinline Ref_14103C2B0() : pBlock(nullptr) {}
    __forceinline Ref_14103C2B0(Block_14103C2B0* p) : pBlock(p)
    {
        if (pBlock)
            _InterlockedIncrement(&pBlock->nUses);
    }
    __forceinline Ref_14103C2B0(const Ref_14103C2B0& tOther) : pBlock(tOther.pBlock)
    {
        if (pBlock)
            _InterlockedIncrement(&pBlock->nUses);
    }
    __forceinline ~Ref_14103C2B0()
    {
        if (pBlock && _InterlockedExchangeAdd(&pBlock->nUses, -1) == 1)
        {
            Block_14103C2B0* p = pBlock;
            ((const BlockVtbl_14103C100*)p->pVtbl)->pfnDestroy(p, 0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
    __forceinline Ref_14103C2B0& operator=(Ref_14103C2B0&& tOther)
    {
        Ref_14103C2B0 tOld;
        tOld.pBlock = pBlock;
        pBlock = tOther.pBlock;
        tOther.pBlock = nullptr;
        sub_00000001405AD780(&tOld, nullptr);
        return *this;
    }
};

struct Size_14103C100
{
    int nX;
    int nY;
    int nZ;
};

__declspec(noalias) void sub_0000000141057490(const char* pFrom, char* pTo, unsigned int nSize);   // 0x0000000141057490
__declspec(noalias) unsigned int sub_0000000140FCA660(int nKind, void* pSource);   // 0x0000000140FCA660
__declspec(noalias) void sub_0000000141057020(const char* pFrom, char* pTo, int nKind, void* pSource);   // 0x0000000141057020

static __forceinline Ref_14103C2B0 AllocateBlock_14103C100(unsigned int nSize)
{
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
            return Ref_14103C2B0(pBlock);
        }
    }
    return Ref_14103C2B0();
}

// 0x000000014103BE80
static __declspec(noinline) Ref_14103C2B0 sub_000000014103BE80(const Ref_14103C2B0& tFrom, void* pSource, void* pUnused, int nKind)
{
    Ref_14103C2B0 tResult = AllocateBlock_14103C100(sub_0000000140FCA660(nKind, pSource));
    if (tResult.pBlock)
        sub_0000000141057020(tFrom.pBlock->pPayload, tResult.pBlock->pPayload, nKind, pSource);
    return tResult;
}

static __forceinline Ref_14103C2B0 AllocateColor_14103C100(unsigned int nSize)
{
    Block_14103C2B0* pBlock;
    if (g_0000000141CF8060)
        pBlock = (Block_14103C2B0*)g_0000000141CF8060(nSize + 0x2F, 8, 0);
    else
        pBlock = (Block_14103C2B0*)sub_0000000140771E50(nSize + 0x2F, 8, 0);
    if (pBlock)
    {
        pBlock->nUses = 0;
        pBlock->nWeaks = 0;
        pBlock->pVtbl = g_0000000141669E28;
        pBlock->nSize = nSize;
        pBlock->pPayload = (char*)(((unsigned long long)pBlock + 0x2F) & ~0xFull);
        return Ref_14103C2B0(pBlock);
    }
    return Ref_14103C2B0();
}

static __forceinline unsigned int GetSize_14103C100(const Size_14103C100* pSize)
{
    int nPixels = pSize->nX * (pSize->nZ * LoadB(pSize->nY));
    return nPixels * 4;
}

// Converts an image's pixels: a source that others share is first replaced by a block of its own.
// 0x000000014103C100
Ref_14103C2B0 sub_000000014103C100(const Ref_14103C2B0& tFrom, Size_14103C100* pSize, void* pUnused, int nKind)
{
    unsigned int nSize = GetSize_14103C100(pSize);
    Ref_14103C2B0 tSource(tFrom);
    long nUses = tFrom.pBlock->nUses;
    if (nUses != 1)
    {
        tSource = AllocateColor_14103C100(nSize);
        if (!tSource.pBlock)
            return Ref_14103C2B0();
    }
    sub_0000000141057490(tFrom.pBlock->pPayload, tSource.pBlock->pPayload, nSize);
    return sub_000000014103BE80(tSource, pSize, nullptr, nKind);
}
