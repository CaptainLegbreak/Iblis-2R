
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
template<class T> __forceinline T LoadB(const T& r) { _ReadWriteBarrier(); const T n = r; _ReadWriteBarrier(); return n; }
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
__declspec(noalias) void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
__declspec(noalias) void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern const char g_0000000141756F50[];   // 0x0000000141756F50

struct BlockVtbl_1410C03D0
{
    void (*pfnDestroy)(void* pThis, int nFlags);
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

struct Ref_1410C0580;
__declspec(noalias) void sub_000000014061D0E0(Ref_1410C0580* pRef, Block_1410C0580* pShared);   // 0x000000014061D0E0

struct Ref_1410C0580
{
    Block_1410C0580* pBlock;

    __forceinline Ref_1410C0580() : pBlock(nullptr) {}
    __forceinline Ref_1410C0580(Block_1410C0580* p) : pBlock(p)
    {
        if (pBlock)
            _InterlockedIncrement(&pBlock->nUses);
    }
    __forceinline Ref_1410C0580(const Ref_1410C0580& tOther) : pBlock(tOther.pBlock)
    {
        if (pBlock)
            _InterlockedIncrement(&pBlock->nUses);
    }
    __forceinline ~Ref_1410C0580()
    {
        if (pBlock && _InterlockedExchangeAdd(&pBlock->nUses, -1) == 1)
        {
            Block_1410C0580* p = pBlock;
            ((const BlockVtbl_1410C03D0*)p->pVtbl)->pfnDestroy(p, 0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
    __forceinline Ref_1410C0580& operator=(Ref_1410C0580&& tOther)
    {
        Ref_1410C0580 tOld;
        tOld.pBlock = pBlock;
        pBlock = tOther.pBlock;
        tOther.pBlock = nullptr;
        sub_000000014061D0E0(&tOld, nullptr);
        return *this;
    }
};

struct Size_1410C03D0
{
    int nX;
    int nY;
    int nZ;
};

__declspec(noalias) void sub_00000001410DB760(const char* pFrom, char* pTo, unsigned int nSize);   // 0x00000001410DB760
__declspec(noalias) unsigned int sub_000000014104E930(int nKind, void* pSource);   // 0x000000014104E930
__declspec(noalias) void sub_00000001410DB2F0(const char* pFrom, char* pTo, int nKind, void* pSource);   // 0x00000001410DB2F0

static __forceinline Ref_1410C0580 AllocateBlock_1410C03D0(unsigned int nSize)
{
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
            return Ref_1410C0580(pBlock);
        }
    }
    return Ref_1410C0580();
}

// 0x00000001410C0150
static __declspec(noinline) Ref_1410C0580 sub_00000001410C0150(const Ref_1410C0580& tFrom, void* pSource, void* pUnused, int nKind)
{
    Ref_1410C0580 tResult = AllocateBlock_1410C03D0(sub_000000014104E930(nKind, pSource));
    if (tResult.pBlock)
        sub_00000001410DB2F0(tFrom.pBlock->pPayload, tResult.pBlock->pPayload, nKind, pSource);
    return tResult;
}

static __forceinline Ref_1410C0580 AllocateColor_1410C03D0(unsigned int nSize)
{
    Block_1410C0580* pBlock;
    if (g_0000000141DE7268)
        pBlock = (Block_1410C0580*)g_0000000141DE7268(nSize + 0x2F, 8, 0);
    else
        pBlock = (Block_1410C0580*)sub_00000001407E2F70(nSize + 0x2F, 8, 0);
    if (pBlock)
    {
        pBlock->nUses = 0;
        pBlock->nWeaks = 0;
        pBlock->pVtbl = g_0000000141756F50;
        pBlock->nSize = nSize;
        pBlock->pPayload = (char*)(((unsigned long long)pBlock + 0x2F) & ~0xFull);
        return Ref_1410C0580(pBlock);
    }
    return Ref_1410C0580();
}

static __forceinline unsigned int GetSize_1410C03D0(const Size_1410C03D0* pSize)
{
    int nPixels = pSize->nX * (pSize->nZ * LoadB(pSize->nY));
    return nPixels * 4;
}

// Converts an image's pixels: a source that others share is first replaced by a block of its own.
// 0x00000001410C03D0
Ref_1410C0580 sub_00000001410C03D0(const Ref_1410C0580& tFrom, Size_1410C03D0* pSize, void* pUnused, int nKind)
{
    Ref_1410C0580 tSource(tFrom);
    long nUses = tFrom.pBlock->nUses;
    unsigned int nSize = GetSize_1410C03D0(pSize);
    if (nUses != 1)
    {
        tSource = AllocateColor_1410C03D0(nSize);
        if (!tSource.pBlock)
            return Ref_1410C0580();
    }
    sub_00000001410DB760(tFrom.pBlock->pPayload, tSource.pBlock->pPayload, nSize);
    return sub_00000001410C0150(tSource, pSize, nullptr, nKind);
}
