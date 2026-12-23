// iblis: std:c++17
// Maps the pixels of an image through the byte table, in place when the caller holds the only reference, otherwise in a new block.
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
struct Place_1410BE7B0 {};
inline void* operator new(unsigned long long, void* pWhere, Place_1410BE7B0) noexcept { return pWhere; }

// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
struct Block_1410BE7B0
{
    const void* pVtbl;
    void Destroy(int nFlags) { (*(void (**)(void*, int))pVtbl)(this, nFlags); }
    long nRefs;
    volatile long nWeaks;
    unsigned char* pPayload;
    unsigned int nSize;
    explicit Block_1410BE7B0(unsigned int nBytes) { pVtbl = g_0000000141756F50; nRefs = 0; nWeaks = 0; nSize = nBytes; pPayload = (unsigned char*)(((unsigned long long)this + 0x2F) & ~0xFull); } 
};
struct Shared_0000000140614050;
struct SharedRef_0000000140614050;
__declspec(noalias) void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

// A counted reference to a block.
struct Ref_1410BE7B0
{
    Block_1410BE7B0* pBlock;

    Ref_1410BE7B0() : pBlock(nullptr) {}
    explicit Ref_1410BE7B0(Block_1410BE7B0* p) : pBlock(p)
    {
        if (pBlock)
            _InterlockedIncrement((volatile long*)&pBlock->nRefs);
    }
    Ref_1410BE7B0(const Ref_1410BE7B0& o) : pBlock(o.pBlock)
    {
        if (pBlock)
            _InterlockedIncrement((volatile long*)&pBlock->nRefs);
    }
    Ref_1410BE7B0(Ref_1410BE7B0&& o) : pBlock(o.pBlock) { o.pBlock = nullptr; }
    ~Ref_1410BE7B0() { Release(); }
    __forceinline void Release()
    {
        if (pBlock && --*(std::atomic<long>*)&pBlock->nRefs == 0)
        {
            Block_1410BE7B0* pOld = pBlock;
            pOld->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pOld, 0);
            else
                sub_00000001407E3030(pOld, 0);
        }
    }
    Ref_1410BE7B0& operator=(Ref_1410BE7B0&& o)
    {
        Block_1410BE7B0* p = pBlock; pBlock = o.pBlock; o.pBlock = p;
        sub_000000014061D0E0((SharedRef_0000000140614050*)&o, nullptr);
        return *this;
    }
    bool IsUnique() const { return *(volatile long*)&pBlock->nRefs == 1; }
};

// non-original: stands in for inlined code with a small byte buffer that the compiler drops again; it moves the temporary into the frame.
__forceinline void DroppedBuffer_1410BE7B0(int n) { char aBuffer[16]; aBuffer[n & 15] = 0; }

struct Pad_1410BE7B0 { char a[16]; void Clear() { a[0] = 0; } };
struct Ref16_1410BE7B0 : Ref_1410BE7B0 { void* pUnused; explicit Ref16_1410BE7B0(Block_1410BE7B0* p) : Ref_1410BE7B0(p) {} };
struct Dims_1410BE7B0
{
    int aSize[3];    // 0x00

    int Count() const { int n = aSize[0]; for (int i = 1; i < 3; ++i) n *= aSize[i]; return n; }
};

inline void* Allocate_1410BE7B0(unsigned long long nSize, unsigned long long nAlign)
{
    if (!nSize)
        return nullptr;
    return g_0000000141DE7268 ? g_0000000141DE7268(nSize, nAlign, 0) : sub_00000001407E2F70(nSize, nAlign, 0);
}
inline Ref_1410BE7B0 Make_1410BE7B0(unsigned int nSize)
{
    return Ref_1410BE7B0(new (Allocate_1410BE7B0(nSize + 0x2F, 8), Place_1410BE7B0()) Block_1410BE7B0(nSize));
}

static __forceinline Block_1410BE7B0* MakeA(unsigned int nSize) { return new (Allocate_1410BE7B0(nSize + 0x2F, 8), Place_1410BE7B0()) Block_1410BE7B0(nSize); }
static __forceinline Block_1410BE7B0* MakeB(unsigned int nSize) { void* p = Allocate_1410BE7B0(nSize + 0x2F, 8); if (!p) return nullptr; return new (p, Place_1410BE7B0()) Block_1410BE7B0(nSize); }
static __forceinline Block_1410BE7B0* MakeC(unsigned int nSize) { void* p = Allocate_1410BE7B0(nSize + 0x2F, 8); Block_1410BE7B0* b = nullptr; if (p) { b = new (p, Place_1410BE7B0()) Block_1410BE7B0(nSize); } return b; }
static __forceinline Block_1410BE7B0* MakeD(unsigned int nSize) { Block_1410BE7B0* p = (Block_1410BE7B0*)Allocate_1410BE7B0(nSize + 0x2F, 8); if (p) new (p, Place_1410BE7B0()) Block_1410BE7B0(nSize); return p; }
template<class T, class A> static __forceinline T* Construct(void* p, A&& a) { return p ? new (p, Place_1410BE7B0()) T(a) : nullptr; }
static __forceinline Block_1410BE7B0* MakeE(unsigned int nSize) { return Construct<Block_1410BE7B0>(Allocate_1410BE7B0(nSize + 0x2F, 8), nSize); }
static __forceinline Block_1410BE7B0* MakeF(const unsigned int& nSize) { void* const p = Allocate_1410BE7B0(nSize + 0x2F, 8); Block_1410BE7B0* b = static_cast<Block_1410BE7B0*>(p); if (b != nullptr) ::new (b, Place_1410BE7B0()) Block_1410BE7B0(nSize); return b; }
void sub_00000001410DB760(const unsigned char* pSrc, unsigned char* pDst, unsigned int nSize);   // 0x00000001410DB760

// 0x00000001410BE7B0
Ref_1410BE7B0 sub_00000001410BE7B0(const Ref_1410BE7B0& tSource, const Dims_1410BE7B0& tDims)
{
    
    
    const bool bUnique = tSource.IsUnique();
    Ref_1410BE7B0 tOut(tSource);
    if (!bUnique)
    {
        const unsigned int nSize = tDims.Count() * 4;
        { Ref16_1410BE7B0 tNew(new (Allocate_1410BE7B0(nSize + 0x2F, 8), Place_1410BE7B0()) Block_1410BE7B0(nSize)); Block_1410BE7B0* pOld = tOut.pBlock; tOut.pBlock = tNew.pBlock; tNew.pBlock = pOld; sub_000000014061D0E0((SharedRef_0000000140614050*)&tNew, nullptr); }
        if (!tOut.pBlock)
            return Ref_1410BE7B0();
    }
    sub_00000001410DB760(tSource.pBlock->pPayload, tOut.pBlock->pPayload, tDims.Count() * 4);
    return tOut;
}
