// iblis: std:c++17
// Remaps a 4-bit-per-channel image through the curve at 0x141E0F300: in place when the source block is not shared, else into a new block of the same size.

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
template<class T> __forceinline T LoadB(const T& r) { _ReadWriteBarrier(); const T n = r; _ReadWriteBarrier(); return n; }
extern "C" long _InterlockedIncrement(long volatile* pAddend);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
__declspec(noalias) void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
__declspec(noalias) void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern const char g_0000000141756F50[];   // 0x0000000141756F50
extern const unsigned char g_0000000141E0F300[];   // 0x0000000141E0F300

__declspec(noalias) void sub_00000001410DB690(const unsigned char* pSrc, unsigned char* pDst, unsigned int nBytes, const unsigned char* pCurve);   // 0x00000001410DB690

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};

// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
struct Block_1410C1B30
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    unsigned char* pPayload;                // 0x10
    unsigned int nSize;                     // 0x18
};

struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;

    ~SharedRef_0000000140614050()
    {
        Shared_0000000140614050* pOld = pShared;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pOld, 0);
            else
                sub_00000001407E3030(pOld, 0);
        }
    }
};
__declspec(noalias) void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

struct Ref_1410C1B30
{
    Block_1410C1B30* pBlock;
};

struct Dims_1410C1B30
{
    unsigned int nWidth;     // 0x00
    unsigned int nHeight;    // 0x04
    unsigned int nDepth;     // 0x08
};

inline Block_1410C1B30* MakeBlock_1410C1B30(unsigned int nSize)
{
    Block_1410C1B30* pBlock;
    if (g_0000000141DE7268)
        pBlock = (Block_1410C1B30*)g_0000000141DE7268(nSize + 0x2F, 8, 0);
    else
        pBlock = (Block_1410C1B30*)sub_00000001407E2F70(nSize + 0x2F, 8, 0);
    if (pBlock)
    {
        pBlock->nRefs = 0;
        *(const void**)pBlock = g_0000000141756F50;
        pBlock->nWeaks = 0;
        pBlock->pPayload = (unsigned char*)(((unsigned long long)pBlock + 0x2F) & ~0xFull);
        pBlock->nSize = nSize;
        _InterlockedIncrement(&pBlock->nRefs);
    }
    return pBlock;
}

// 0x00000001410C1B30
Ref_1410C1B30* sub_00000001410C1B30(Ref_1410C1B30* pResult, const Ref_1410C1B30& rSource, const Dims_1410C1B30* pDims, void* pUnused)
{
    const bool bUnique = LoadB(rSource.pBlock->nRefs) == 1;
    const unsigned int nSize = pDims->nWidth * (pDims->nDepth * pDims->nHeight) * 2;
    Block_1410C1B30* pOut = rSource.pBlock;
    if (pOut)
        _InterlockedIncrement(&pOut->nRefs);
    if (!bUnique)
    {
        Block_1410C1B30* pNew = MakeBlock_1410C1B30(nSize);
        {
            SharedRef_0000000140614050 tOld{ (Shared_0000000140614050*)pOut };
            sub_000000014061D0E0(&tOld, nullptr);
        }
        pOut = pNew;
        if (!pOut)
        {
            pResult->pBlock = nullptr;
            return pResult;
        }
    }
    sub_00000001410DB690(rSource.pBlock->pPayload, pOut->pPayload, nSize, g_0000000141E0F300);
    pResult->pBlock = pOut;
    return pResult;
}
