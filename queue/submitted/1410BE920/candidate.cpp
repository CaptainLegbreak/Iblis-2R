// iblis: std:c++17
// Drops the fourth channel of an image: 4-byte pixels become 3-byte ones, in place when the caller holds the only reference, otherwise in a new block.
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


extern const char g_0000000141756F50[];   // 0x0000000141756F50
struct Place_1410BE920 {};
inline void* operator new(unsigned long long, void* pWhere, Place_1410BE920) noexcept { return pWhere; }

// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
struct Block_1410BE920
{
    const void* pVtbl;
    void Destroy(int nFlags) { (*(void (**)(void*, int))pVtbl)(this, nFlags); }
    long nRefs;
    volatile long nWeaks;
    unsigned char* pPayload;
    unsigned int nSize;
    explicit Block_1410BE920(unsigned int nBytes) { nRefs = 0; nWeaks = 0; pVtbl = g_0000000141756F50; nSize = nBytes; pPayload = (unsigned char*)(((unsigned long long)this + 0x2F) & ~0xFull); }
};
struct Shared_0000000140614050;
struct SharedRef_0000000140614050;
__declspec(noalias) void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

// A counted reference to a block.
struct Ref_1410BE920
{
    Block_1410BE920* pBlock;

    Ref_1410BE920() : pBlock(nullptr) {}
    explicit Ref_1410BE920(Block_1410BE920* p) : pBlock(p)
    {
        if (pBlock)
            _InterlockedIncrement((volatile long*)&pBlock->nRefs);
    }
    Ref_1410BE920(const Ref_1410BE920& o) : pBlock(o.pBlock)
    {
        if (pBlock)
            _InterlockedIncrement((volatile long*)&pBlock->nRefs);
    }
    Ref_1410BE920(Ref_1410BE920&& o) : pBlock(o.pBlock) { o.pBlock = nullptr; }
    ~Ref_1410BE920() { Release(); }
    __forceinline void Release()
    {
        if (pBlock && (*(std::atomic<long>*)&pBlock->nRefs)-- == 1)
        {
            Block_1410BE920* pOld = pBlock;
            pOld->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pOld, 0);
            else
                sub_00000001407E3030(pOld, 0);
        }
    }
    Ref_1410BE920& operator=(Ref_1410BE920&& o)
    {
        Block_1410BE920* p = pBlock; pBlock = o.pBlock; o.pBlock = p;
        sub_000000014061D0E0((SharedRef_0000000140614050*)&o, nullptr);
        return *this;
    }
    bool IsUnique() const { return *(volatile long*)&pBlock->nRefs == 1; }
};

struct Dims_1410BE920
{
    int aSize[3];    // 0x00

    int Count() const { int n = aSize[0]; for (int i = 1; i < 3; ++i) n *= aSize[i]; return n; }
};

inline void* Allocate_1410BE920(unsigned long long nSize, unsigned long long nAlign)
{
    if (!nSize)
        return nullptr;
    return g_0000000141DE7268 ? g_0000000141DE7268(nSize, nAlign, 0) : sub_00000001407E2F70(nSize, nAlign, 0);
}
inline Ref_1410BE920 Make_1410BE920(unsigned int nSize)
{
    return Ref_1410BE920(new (Allocate_1410BE920(nSize + 0x2F, 8), Place_1410BE920()) Block_1410BE920(nSize));
}

// 0x00000001410BE920
Ref_1410BE920 sub_00000001410BE920(const Ref_1410BE920& tSource, const Dims_1410BE920& tDims)
{
    const bool bUnique = tSource.IsUnique();
    const unsigned int nSize = tDims.Count() * 3;
    Ref_1410BE920 tOut(tSource);
    if (!bUnique)
    {
        tOut = Make_1410BE920(nSize);
        if (!tOut.pBlock)
            return Ref_1410BE920();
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
