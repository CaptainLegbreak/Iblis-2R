// Returns an image of 8-byte pixels made from one of 4-byte pixels, or nothing when there is no memory for it.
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
// Converts pixels; the calls also pass where each side starts, which it does not read.
void sub_000000014107D8C0(const unsigned char* pSrc, const unsigned char* pSrcStart, unsigned char* pDst, unsigned char* pDstStart, unsigned int nSize);   // 0x000000014107D8C0

extern const char g_0000000141756F50[];   // 0x0000000141756F50
struct Place_1410C0AA0 {};
inline void* operator new(unsigned long long, void* pWhere, Place_1410C0AA0) noexcept { return pWhere; }

// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
struct Block_1410C0AA0
{
    const void* pVtbl;
    void Destroy(int nFlags) { (*(void (**)(void*, int))pVtbl)(this, nFlags); }
    long nRefs;
    volatile long nWeaks;
    unsigned char* pPayload;
    unsigned int nSize;
    explicit Block_1410C0AA0(unsigned int nBytes) { Init(nBytes); }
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
struct Ref_1410C0AA0
{
    Block_1410C0AA0* pBlock;

    Ref_1410C0AA0() : pBlock(nullptr) {}
    explicit Ref_1410C0AA0(Block_1410C0AA0* p) : pBlock(p)
    {
        if (pBlock)
            _InterlockedIncrement((volatile long*)&pBlock->nRefs);
    }
    Ref_1410C0AA0(const Ref_1410C0AA0& o) : pBlock(o.pBlock)
    {
        if (pBlock)
            _InterlockedIncrement((volatile long*)&pBlock->nRefs);
    }
    Ref_1410C0AA0(Ref_1410C0AA0&& o) : pBlock(o.pBlock) { o.pBlock = nullptr; }
    ~Ref_1410C0AA0() { Release(); }
    __forceinline void Release()
    {
        Block_1410C0AA0* const p = pBlock;
        if (p && (*(std::atomic<long>*)&p->nRefs)-- == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
    Ref_1410C0AA0& operator=(Ref_1410C0AA0&& o)
    {
        Block_1410C0AA0* p = pBlock; pBlock = o.pBlock; o.pBlock = p;
        sub_000000014061D0E0((SharedRef_0000000140614050*)&o, nullptr);
        return *this;
    }
    bool IsUnique() const { return *(volatile long*)&pBlock->nRefs == 1; }
};

struct Dims_1410C0AA0
{
    int aSize[3];    // 0x00

    int Count() const { int n = aSize[0]; for (int i = 0; i < 2; ++i) n *= aSize[2 - i]; return n; }
};

inline void* Allocate_1410C0AA0(unsigned long long nSize, unsigned long long nAlign)
{
    return g_0000000141DE7268 ? g_0000000141DE7268(nSize, nAlign, 0) : sub_00000001407E2F70(nSize, nAlign, 0);
}

__forceinline Block_1410C0AA0* Make_1410C0AA0(unsigned int nSize)
{
    Block_1410C0AA0* p = (Block_1410C0AA0*)Allocate_1410C0AA0(nSize + 0x2F, 8);
    if (!p) return nullptr;
    p->Init(nSize);
    return p;
}

// 0x00000001410C0AA0
Ref_1410C0AA0 sub_00000001410C0AA0(const Ref_1410C0AA0& tSource, const Dims_1410C0AA0& tDims)
{
    const unsigned int nCount = tDims.Count();
    Ref_1410C0AA0 tOut(Make_1410C0AA0(nCount * 8));
    if (tOut.pBlock)
        sub_000000014107D8C0(tSource.pBlock->pPayload, tSource.pBlock->pPayload, tOut.pBlock->pPayload, tOut.pBlock->pPayload, nCount * 4);
    return tOut;
}
