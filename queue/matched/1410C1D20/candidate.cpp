// iblis: std:c++17
// Remaps a 4-bit-per-channel image through the curve at 0x141E0F400: in place when the source block is not shared, else into a new block of the same size.
#include <atomic>
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called (memory, flags), since it stands in for the hook

extern unsigned char g_0000000141E0F400[];   // 0x0000000141E0F400
void sub_00000001410DB690(const unsigned char* pSrc, unsigned char* pDst, unsigned int nSize, const unsigned char* pCurve);   // 0x00000001410DB690

struct Place_1410C1D20 {};
inline void* operator new(unsigned long long, void* pWhere, Place_1410C1D20) noexcept { return pWhere; }

// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
struct Block_1410C1D20
{
    virtual void* Destroy(int nFlags);   // 0x000000014005F380
    long nRefs;
    volatile long nWeaks;
    unsigned char* pPayload;
    unsigned int nSize;
    explicit Block_1410C1D20(unsigned int nBytes) { nRefs = 0; nWeaks = 0; pPayload = (unsigned char*)(((unsigned long long)this + 0x2F) & ~0xFull); nSize = nBytes; }
};
struct Shared_0000000140614050;
struct SharedRef_0000000140614050;
__declspec(noalias) void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

// A counted reference to a block.
struct Ref_1410C1D20
{
    Block_1410C1D20* pBlock;

    Ref_1410C1D20() : pBlock(nullptr) {}
    explicit Ref_1410C1D20(Block_1410C1D20* p) : pBlock(p)
    {
        if (pBlock)
            _InterlockedIncrement((volatile long*)&pBlock->nRefs);
    }
    Ref_1410C1D20(const Ref_1410C1D20& o) : pBlock(o.pBlock)
    {
        if (pBlock)
            _InterlockedIncrement((volatile long*)&pBlock->nRefs);
    }
    Ref_1410C1D20(Ref_1410C1D20&& o) : pBlock(o.pBlock) { o.pBlock = nullptr; }
    ~Ref_1410C1D20() { Release(); }
    __forceinline void Release()
    {
        if (pBlock && (*(std::atomic<long>*)&pBlock->nRefs)-- == 1)
        {
            Block_1410C1D20* pOld = pBlock;
            pOld->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pOld, 0);
            else
                sub_00000001407E3030(pOld, 0);
        }
    }
    Ref_1410C1D20& operator=(Ref_1410C1D20&& o)
    {
        Block_1410C1D20* p = pBlock; pBlock = o.pBlock; o.pBlock = p;
        sub_000000014061D0E0((SharedRef_0000000140614050*)&o, nullptr);
        return *this;
    }
    bool IsUnique() const { return *(volatile long*)&pBlock->nRefs == 1; }
};

struct Dims_1410C1D20
{
    int aSize[3];    // 0x00

    int Count() const { int n = aSize[0]; for (int i = 1; i < 3; ++i) n *= aSize[i]; return n; }
};

inline void* Allocate_1410C1D20(unsigned long long nSize, unsigned long long nAlign)
{
    return g_0000000141DE7268 ? g_0000000141DE7268(nSize, nAlign, 0) : sub_00000001407E2F70(nSize, nAlign, 0);
}
inline Ref_1410C1D20 Make_1410C1D20(unsigned int nSize)
{
    return Ref_1410C1D20(new (Allocate_1410C1D20(nSize + 0x2F, 8), Place_1410C1D20()) Block_1410C1D20(nSize));
}

// 0x00000001410C1D20
Ref_1410C1D20 sub_00000001410C1D20(const Ref_1410C1D20& tSource, const Dims_1410C1D20& tDims, void* pUnused)
{
    const bool bUnique = tSource.IsUnique();
    const unsigned int nSize = tDims.Count() * 2;
    Ref_1410C1D20 tOut(tSource);
    if (!bUnique)
    {
        tOut = Make_1410C1D20(nSize);
        if (!tOut.pBlock)
            return Ref_1410C1D20();
    }
    sub_00000001410DB690(tSource.pBlock->pPayload, tOut.pBlock->pPayload, nSize, g_0000000141E0F400);
    return tOut;
}
