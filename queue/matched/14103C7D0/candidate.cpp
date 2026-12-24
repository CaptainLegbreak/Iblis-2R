// Returns an image of 8-byte pixels made from one of 4-byte pixels, or nothing when there is no memory for it.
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
// Converts pixels; the calls also pass where each side starts, which it does not read.
void sub_0000000140FF95F0(const unsigned char* pSrc, const unsigned char* pSrcStart, unsigned char* pDst, unsigned char* pDstStart, unsigned int nSize);   // 0x0000000140FF95F0

extern const char g_0000000141669E28[];   // 0x0000000141669E28
struct Place_14103C7D0 {};
inline void* operator new(unsigned long long, void* pWhere, Place_14103C7D0) noexcept { return pWhere; }

// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
struct Block_14103C7D0
{
    const void* pVtbl;
    void Destroy(int nFlags) { (*(void (**)(void*, int))pVtbl)(this, nFlags); }
    long nRefs;
    volatile long nWeaks;
    unsigned char* pPayload;
    unsigned int nSize;
    explicit Block_14103C7D0(unsigned int nBytes) { Init(nBytes); }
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
struct Ref_14103C7D0
{
    Block_14103C7D0* pBlock;

    Ref_14103C7D0() : pBlock(nullptr) {}
    explicit Ref_14103C7D0(Block_14103C7D0* p) : pBlock(p)
    {
        if (pBlock)
            _InterlockedIncrement((volatile long*)&pBlock->nRefs);
    }
    Ref_14103C7D0(const Ref_14103C7D0& o) : pBlock(o.pBlock)
    {
        if (pBlock)
            _InterlockedIncrement((volatile long*)&pBlock->nRefs);
    }
    Ref_14103C7D0(Ref_14103C7D0&& o) : pBlock(o.pBlock) { o.pBlock = nullptr; }
    ~Ref_14103C7D0() { Release(); }
    __forceinline void Release()
    {
        Block_14103C7D0* const p = pBlock;
        if (p && (*(std::atomic<long>*)&p->nRefs)-- == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
    Ref_14103C7D0& operator=(Ref_14103C7D0&& o)
    {
        Block_14103C7D0* p = pBlock; pBlock = o.pBlock; o.pBlock = p;
        sub_00000001405AD780((SharedRef_00000001405A5060*)&o, nullptr);
        return *this;
    }
    bool IsUnique() const { return *(volatile long*)&pBlock->nRefs == 1; }
};

struct Dims_14103C7D0
{
    int aSize[3];    // 0x00

    int Count() const { int n = aSize[0]; for (int i = 0; i < 2; ++i) n *= aSize[2 - i]; return n; }
};

inline void* Allocate_14103C7D0(unsigned long long nSize, unsigned long long nAlign)
{
    return g_0000000141CF8060 ? g_0000000141CF8060(nSize, nAlign, 0) : sub_0000000140771E50(nSize, nAlign, 0);
}

__forceinline Block_14103C7D0* Make_14103C7D0(unsigned int nSize)
{
    Block_14103C7D0* p = (Block_14103C7D0*)Allocate_14103C7D0(nSize + 0x2F, 8);
    if (!p) return nullptr;
    p->Init(nSize);
    return p;
}

// 0x000000014103C7D0
Ref_14103C7D0 sub_000000014103C7D0(const Ref_14103C7D0& tSource, const Dims_14103C7D0& tDims)
{
    const unsigned int nCount = tDims.Count();
    Ref_14103C7D0 tOut(Make_14103C7D0(nCount * 8));
    if (tOut.pBlock)
        sub_0000000140FF95F0(tSource.pBlock->pPayload, tSource.pBlock->pPayload, tOut.pBlock->pPayload, tOut.pBlock->pPayload, nCount * 4);
    return tOut;
}
