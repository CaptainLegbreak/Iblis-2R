// iblis: std:c++17
// Returns an image of 4-byte pixels built from a pixel buffer: converted in place when the caller holds the only reference, otherwise into a new buffer.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <atomic>
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called (memory, flags), since it stands in for the hook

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

extern const char g_0000000141669E28[];   // 0x0000000141669E28
struct Place_14103B330 {};
inline void* operator new(unsigned long long, void* pWhere, Place_14103B330) noexcept { return pWhere; }

// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
struct Block_14103B330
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
        pVtbl = g_0000000141669E28;
        nSize = nBytes;
        pPayload = (unsigned char*)(((unsigned long long)this + 0x2F) & ~0xFull);
    }
};
struct Shared_00000001405A5060;
struct SharedRef_00000001405A5060;
__declspec(noalias) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

// A counted reference to a block.
struct Ref_14103B330
{
    Block_14103B330* pBlock;

    Ref_14103B330() : pBlock(nullptr) {}
    explicit Ref_14103B330(Block_14103B330* p) : pBlock(p)
    {
        if (pBlock)
            _InterlockedIncrement((volatile long*)&pBlock->nRefs);
    }
    Ref_14103B330(const Ref_14103B330& o) : pBlock(o.pBlock)
    {
        if (pBlock)
            _InterlockedIncrement((volatile long*)&pBlock->nRefs);
    }
    Ref_14103B330(Ref_14103B330&& o) : pBlock(o.pBlock) { o.pBlock = nullptr; }
    ~Ref_14103B330() { Release(); }
    __forceinline void Release()
    {
        if (pBlock && (*(std::atomic<long>*)&pBlock->nRefs)-- == 1)
        {
            Block_14103B330* pOld = pBlock;
            pOld->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pOld, 0);
            else
                sub_0000000140771F10(pOld, 0);
        }
    }
    Ref_14103B330& operator=(Ref_14103B330&& o)
    {
        Block_14103B330* p = pBlock; pBlock = o.pBlock; o.pBlock = p;
        sub_00000001405AD780((SharedRef_00000001405A5060*)&o, nullptr);
        return *this;
    }
    bool IsUnique() const { return *(volatile long*)&pBlock->nRefs == 1; }
};

struct Dims_14103B330
{
    int aSize[3];    // 0x00

    int Count() const { int n = aSize[0]; for (int i = 2; i > 0; --i) n *= aSize[i]; return n; }
};

inline void* Allocate_14103B330(unsigned long long nSize, unsigned long long nAlign)
{
    return g_0000000141CF8060 ? g_0000000141CF8060(nSize, nAlign, 0) : sub_0000000140771E50(nSize, nAlign, 0);
}

__declspec(noalias) Ref_14103B330 sub_000000014103AF30(const Ref_14103B330& tBuffer, const Dims_14103B330& tDims, int nPixelSize, int nArg5, void* pArg6);   // 0x000000014103AF30

// 0x000000014103B330
Ref_14103B330 sub_000000014103B330(const Ref_14103B330& tSource, const Dims_14103B330& tDims, int nFormat, int nArg5, void* pArg6)
{
    if (tSource.IsUnique())
    {
        sub_0000000141057490(tSource.pBlock->pPayload, tSource.pBlock->pPayload, tDims.Count() * 4);
        return sub_000000014103AF30(tSource, tDims, 4, nArg5, pArg6);
    }
    const unsigned int nSize = tDims.Count() * 4;
    Block_14103B330* pNew = (Block_14103B330*)Allocate_14103B330(nSize + 0x2F, 8);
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
        return Ref_14103B330();
    pNew->Init(nSize);
    Ref_14103B330 tCopy(pNew);
    sub_0000000141057490(tSource.pBlock->pPayload, tCopy.pBlock->pPayload, tDims.Count() * 4);
    return sub_000000014103AF30(tCopy, tDims, 4, nArg5, pArg6);
}
