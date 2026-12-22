// iblis: std:c++17
// Converts a 32-bit-per-pixel image block: in place when the source block is not shared, else into a new block of the same size.
extern "C" long _InterlockedIncrement(long volatile* pAddend);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern const char g_0000000141756F50[];   // 0x0000000141756F50
void sub_00000001410DB7C0(const unsigned char* pSrc, unsigned char* pDst, unsigned int nSize);   // 0x00000001410DB7C0

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};

// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
struct Block_1410BE640
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    unsigned char* pPayload;                // 0x10
    unsigned int nSize;                     // 0x18
};

struct SharedRefBase_1410BE640
{
    Shared_0000000140614050* pShared;

    ~SharedRefBase_1410BE640()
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
struct SharedRef_0000000140614050;
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

struct SharedRef_0000000140614050 : SharedRefBase_1410BE640
{
    ~SharedRef_0000000140614050() { sub_000000014061D0E0(this, nullptr); }
};

struct Ref_1410BE640
{
    Block_1410BE640* pBlock;
};

struct Dims_1410BE640
{
    unsigned int nWidth;     // 0x00
    unsigned int nHeight;    // 0x04
    unsigned int nDepth;     // 0x08

    unsigned int Bytes() const { return nWidth * (nDepth * nHeight) * 4; }
};

inline Block_1410BE640* MakeBlock_1410BE640(unsigned int nSize)
{
    Block_1410BE640* pBlock;
    if (g_0000000141DE7268)
        pBlock = (Block_1410BE640*)g_0000000141DE7268(nSize + 0x2F, 8, 0);
    else
        pBlock = (Block_1410BE640*)sub_00000001407E2F70(nSize + 0x2F, 8, 0);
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

// 0x00000001410BE640
Ref_1410BE640* sub_00000001410BE640(Ref_1410BE640* pResult, const Ref_1410BE640& rSource, const Dims_1410BE640* pDims)
{
    const bool bUnique = rSource.pBlock->nRefs == 1;
    Block_1410BE640* pOut = rSource.pBlock;
    if (pOut)
        _InterlockedIncrement(&pOut->nRefs);
    if (!bUnique)
    {
        {
            SharedRef_0000000140614050 tNew;
            tNew.pShared = (Shared_0000000140614050*)MakeBlock_1410BE640(pDims->Bytes());
            Block_1410BE640* pSwap = pOut;
            pOut = (Block_1410BE640*)tNew.pShared;
            tNew.pShared = (Shared_0000000140614050*)pSwap;
        }
        if (!pOut)
        {
            pResult->pBlock = nullptr;
            return pResult;
        }
    }
    sub_00000001410DB7C0(rSource.pBlock->pPayload, pOut->pPayload, pDims->Bytes());
    pResult->pBlock = pOut;
    return pResult;
}
