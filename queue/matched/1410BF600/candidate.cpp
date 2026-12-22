// iblis: std:c++17
// Returns an image of 4-byte pixels built from a pixel buffer: converted in place when the caller holds the only reference, otherwise into a new buffer.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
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

extern const char g_0000000141756F50[];   // 0x0000000141756F50
struct Place_1410BF600 {};
inline void* operator new(unsigned long long, void* pWhere, Place_1410BF600) noexcept { return pWhere; }

// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
struct Block_1410BF600
{
    const void* pVtbl;
    void Destroy(int nFlags) { (*(void (**)(void*, int))pVtbl)(this, nFlags); }
    long nRefs;
    volatile long nWeaks;
    unsigned char* pPayload;
    unsigned int nSize;
    __forceinline void Init(unsigned int nBytes)
    {
        nRefs = 0;
        nWeaks = 0;
        pVtbl = g_0000000141756F50;
        nSize = nBytes;
        pPayload = (unsigned char*)(((unsigned long long)this + 0x2F) & ~0xFull);
    }
};
struct Shared_0000000140614050;
struct SharedRef_0000000140614050;
__declspec(noalias) void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

// A counted reference to a block.
struct Ref_1410BF600
{
    Block_1410BF600* pBlock;

    Ref_1410BF600() : pBlock(nullptr) {}
    explicit Ref_1410BF600(Block_1410BF600* p) : pBlock(p)
    {
        if (pBlock)
            _InterlockedIncrement((volatile long*)&pBlock->nRefs);
    }
    Ref_1410BF600(const Ref_1410BF600& o) : pBlock(o.pBlock)
    {
        if (pBlock)
            _InterlockedIncrement((volatile long*)&pBlock->nRefs);
    }
    Ref_1410BF600(Ref_1410BF600&& o) : pBlock(o.pBlock) { o.pBlock = nullptr; }
    ~Ref_1410BF600() { Release(); }
    __forceinline void Release()
    {
        if (pBlock && (*(std::atomic<long>*)&pBlock->nRefs)-- == 1)
        {
            Block_1410BF600* pOld = pBlock;
            pOld->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pOld, 0);
            else
                sub_00000001407E3030(pOld, 0);
        }
    }
    Ref_1410BF600& operator=(Ref_1410BF600&& o)
    {
        Block_1410BF600* p = pBlock; pBlock = o.pBlock; o.pBlock = p;
        sub_000000014061D0E0((SharedRef_0000000140614050*)&o, nullptr);
        return *this;
    }
    bool IsUnique() const { return *(volatile long*)&pBlock->nRefs == 1; }
};

struct Dims_1410BF600
{
    int aSize[3];    // 0x00

    int Count() const { int n = aSize[0]; for (int i = 2; i > 0; --i) n *= aSize[i]; return n; }
};

inline void* Allocate_1410BF600(unsigned long long nSize, unsigned long long nAlign)
{
    return g_0000000141DE7268 ? g_0000000141DE7268(nSize, nAlign, 0) : sub_00000001407E2F70(nSize, nAlign, 0);
}

__declspec(noalias) Ref_1410BF600 sub_00000001410BF200(const Ref_1410BF600& tBuffer, const Dims_1410BF600& tDims, int nPixelSize, int nArg5, void* pArg6);   // 0x00000001410BF200

// 0x00000001410BF600
Ref_1410BF600 sub_00000001410BF600(const Ref_1410BF600& tSource, const Dims_1410BF600& tDims, int nFormat, int nArg5, void* pArg6)
{
    if (tSource.IsUnique())
    {
        sub_00000001410DB760(tSource.pBlock->pPayload, tSource.pBlock->pPayload, tDims.Count() * 4);
        return sub_00000001410BF200(tSource, tDims, 4, nArg5, pArg6);
    }
    const unsigned int nSize = tDims.Count() * 4;
    Block_1410BF600* pNew = (Block_1410BF600*)Allocate_1410BF600(nSize + 0x2F, 8);
    {
        // non-original: a use of the payload pointer that leaves no code
        void* pUse;
        if (tSource.pBlock->pPayload)
            pUse = 0;
        else
            pUse = (void*)(tSource.pBlock->pPayload);
        if (pUse)
            _ReadWriteBarrier();
    }
    if (!pNew)
        return Ref_1410BF600();
    pNew->Init(nSize);
    Ref_1410BF600 tCopy(pNew);
    sub_00000001410DB760(tSource.pBlock->pPayload, tCopy.pBlock->pPayload, tDims.Count() * 4);
    return sub_00000001410BF200(tCopy, tDims, 4, nArg5, pArg6);
}
