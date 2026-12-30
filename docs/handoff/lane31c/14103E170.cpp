// Returns an image of 16-byte pixels made from one of 4-byte pixels, or nothing when there is no memory for it.
#include <atomic>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called (memory, flags), since it stands in for the hook

// Converts pixels; the calls also pass where each side starts, which it does not read.
void sub_0000000140FF9100(const char* pSource, void* pUnused, char* pDest, void* pUnused2, int nCount); // 0x0000000140FF9100

extern const char g_0000000141669E28[];   // 0x0000000141669E28
struct Place_14103E170 {};
inline void* operator new(unsigned long long, void* pWhere, Place_14103E170) noexcept { return pWhere; }

// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
struct Block_14103E170
{
    const void* pVtbl;
    void Destroy(int nFlags) { (*(void (**)(void*, int))pVtbl)(this, nFlags); }
    std::atomic<long> nRefs;
    std::atomic<long> nWeaks;
    unsigned char* pPayload;
    unsigned int nSize;
    explicit Block_14103E170(unsigned int nBytes) { Init(nBytes); }
    __forceinline void Init(unsigned int nBytes)
    {
        nRefs.store(0, std::memory_order_relaxed);
        nWeaks.store(0, std::memory_order_relaxed);
        pVtbl = g_0000000141669E28;
        nSize = nBytes;
        pPayload = (unsigned char*)(((unsigned long long)this + 0x2F) & ~0xFull);
    }
};
struct Shared_00000001405A5060;
struct SharedRef_00000001405A5060;
__declspec(noalias) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

// A counted reference to a block.
struct Ref_14103E170
{
    Block_14103E170* pBlock;

    Ref_14103E170() : pBlock(nullptr) {}
    explicit Ref_14103E170(Block_14103E170* p) : pBlock(p)
    {
        if (pBlock)
            ++pBlock->nRefs;
    }
    Ref_14103E170(const Ref_14103E170& o) : pBlock(o.pBlock)
    {
        if (pBlock)
            ++pBlock->nRefs;
    }
    Ref_14103E170(Ref_14103E170&& o) : pBlock(o.pBlock) { o.pBlock = nullptr; }
    ~Ref_14103E170() { Release(); }
    __forceinline void Release()
    {
        Block_14103E170* const p = pBlock;
        if (p && p->nRefs-- == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
    Ref_14103E170& operator=(Ref_14103E170&& o)
    {
        Block_14103E170* p = pBlock; pBlock = o.pBlock; o.pBlock = p;
        sub_00000001405AD780((SharedRef_00000001405A5060*)&o, nullptr);
        return *this;
    }
};

struct Dims_14103E170
{
    int aSize[3];    // 0x00

    int Count() const { int n = aSize[0]; for (int i = 0; i < 2; ++i) n *= aSize[2 - i]; return n; }
};

inline void* Allocate_14103E170(unsigned long long nSize, unsigned long long nAlign)
{
    return g_0000000141CF8060 ? g_0000000141CF8060(nSize, nAlign, 0) : sub_0000000140771E50(nSize, nAlign, 0);
}

__forceinline Block_14103E170* Make_14103E170(unsigned int nSize)
{
    Block_14103E170* p = (Block_14103E170*)Allocate_14103E170(nSize + 0x2F, 8);
    if (!p) return nullptr;
    p->Init(nSize);
    return p;
}

// 0x000000014103E170
Ref_14103E170 sub_000000014103E170(const Ref_14103E170& tSource, const Dims_14103E170& tDims)
{
    const unsigned int nCount = tDims.Count();
    Ref_14103E170 tOut(Make_14103E170(nCount * 16));
    if (tOut.pBlock)
        sub_0000000140FF9100((const char*)tSource.pBlock->pPayload, tSource.pBlock->pPayload, (char*)tOut.pBlock->pPayload, nullptr, nCount * 4);
    return tOut;
}
