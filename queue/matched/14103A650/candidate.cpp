// iblis: std:c++17
// Drops the fourth channel of an image: 4-byte pixels become 3-byte ones, in place when the caller holds the only reference, otherwise in a new block.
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


extern const char g_0000000141669E28[];   // 0x0000000141669E28
struct Place_14103A650 {};
inline void* operator new(unsigned long long, void* pWhere, Place_14103A650) noexcept { return pWhere; }

// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
struct Block_14103A650
{
    const void* pVtbl;
    void Destroy(int nFlags) { (*(void (**)(void*, int))pVtbl)(this, nFlags); }
    long nRefs;
    volatile long nWeaks;
    unsigned char* pPayload;
    unsigned int nSize;
    explicit Block_14103A650(unsigned int nBytes) { nRefs = 0; nWeaks = 0; pVtbl = g_0000000141669E28; nSize = nBytes; pPayload = (unsigned char*)(((unsigned long long)this + 0x2F) & ~0xFull); }
};
struct Shared_00000001405A5060;
struct SharedRef_00000001405A5060;
__declspec(noalias) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

// A counted reference to a block.
struct Ref_14103A650
{
    Block_14103A650* pBlock;

    Ref_14103A650() : pBlock(nullptr) {}
    explicit Ref_14103A650(Block_14103A650* p) : pBlock(p)
    {
        if (pBlock)
            _InterlockedIncrement((volatile long*)&pBlock->nRefs);
    }
    Ref_14103A650(const Ref_14103A650& o) : pBlock(o.pBlock)
    {
        if (pBlock)
            _InterlockedIncrement((volatile long*)&pBlock->nRefs);
    }
    Ref_14103A650(Ref_14103A650&& o) : pBlock(o.pBlock) { o.pBlock = nullptr; }
    ~Ref_14103A650() { Release(); }
    __forceinline void Release()
    {
        if (pBlock && (*(std::atomic<long>*)&pBlock->nRefs)-- == 1)
        {
            Block_14103A650* pOld = pBlock;
            pOld->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pOld, 0);
            else
                sub_0000000140771F10(pOld, 0);
        }
    }
    Ref_14103A650& operator=(Ref_14103A650&& o)
    {
        Block_14103A650* p = pBlock; pBlock = o.pBlock; o.pBlock = p;
        sub_00000001405AD780((SharedRef_00000001405A5060*)&o, nullptr);
        return *this;
    }
    bool IsUnique() const { return *(volatile long*)&pBlock->nRefs == 1; }
};

struct Dims_14103A650
{
    int aSize[3];    // 0x00

    int Count() const { int n = aSize[0]; for (int i = 1; i < 3; ++i) n *= aSize[i]; return n; }
};

inline void* Allocate_14103A650(unsigned long long nSize, unsigned long long nAlign)
{
    if (!nSize)
        return nullptr;
    return g_0000000141CF8060 ? g_0000000141CF8060(nSize, nAlign, 0) : sub_0000000140771E50(nSize, nAlign, 0);
}
inline Ref_14103A650 Make_14103A650(unsigned int nSize)
{
    return Ref_14103A650(new (Allocate_14103A650(nSize + 0x2F, 8), Place_14103A650()) Block_14103A650(nSize));
}

// 0x000000014103A650
Ref_14103A650 sub_000000014103A650(const Ref_14103A650& tSource, const Dims_14103A650& tDims)
{
    const bool bUnique = tSource.IsUnique();
    const unsigned int nSize = tDims.Count() * 3;
    Ref_14103A650 tOut(tSource);
    if (!bUnique)
    {
        tOut = Make_14103A650(nSize);
        if (!tOut.pBlock)
            return Ref_14103A650();
    }
    const unsigned char* pSrc = tSource.pBlock->pPayload;
    unsigned char* pEnd = tOut.pBlock->pPayload + nSize;
    for (unsigned char* p = tOut.pBlock->pPayload; p < pEnd; p += 3)
    {
        p[0] = pSrc[0];
        p[1] = pSrc[1];
        p[2] = pSrc[2];
        pSrc += 4;
    }
    return tOut;
}
