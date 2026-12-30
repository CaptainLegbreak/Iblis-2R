// iblis: std:c++17
// Turns an image of 16-bit floats into one of 4-byte pixels: each value becomes a grey, and the fourth byte is full.
#include <intrin.h>
#include <emmintrin.h>

static __forceinline unsigned int LeadingZeros(const unsigned int n)
{
    unsigned long nBit;
    if (!_BitScanReverse(&nBit, n))
        return 32;
    return 31 - nBit;
}
static __forceinline float AsFloat(const unsigned int n) { return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128((int)n))); }

// 0x00000001407942F0
static __declspec(noinline) float sub_00000001407942F0(const unsigned short nHalf)
{
    const unsigned int n = nHalf;
    if (n & 0x7C00)
    {
        int nBits = n & 0x7FFF;
        nBits += 0x1C000;
        nBits <<= 13;
        return AsFloat(nBits | ((n << 16) & 0x80000000));
    }
    if (unsigned int nMantissa = n & 0x3FF)
    {
        const unsigned int nSign = (n & 0xFFFF8000) << 16;
        nMantissa <<= 13;
        const unsigned int nShift = LeadingZeros(nMantissa) - 8;
        nMantissa <<= nShift;
        nMantissa += (0x70 - nShift) << 23;
        return AsFloat(nMantissa | nSign);
    }
    return AsFloat(n << 16);
}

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
struct Place_14103F330 {};
inline void* operator new(unsigned long long, void* pWhere, Place_14103F330) noexcept { return pWhere; }

// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
struct Block_14103F330
{
    const void* pVtbl;
    void Destroy(int nFlags) { (*(void (**)(void*, int))pVtbl)(this, nFlags); }
    volatile long nRefs;                    // the count that lock inc (0x1410BFD2A) and lock xadd (0x1410BFD99) change
    long nWeaks;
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
// A counted reference to a block.
struct Ref_14103F330
{
    Block_14103F330* pBlock;

    Ref_14103F330() : pBlock(nullptr) {}
    explicit Ref_14103F330(Block_14103F330* p) : pBlock(p)
    {
        if (pBlock)
            _InterlockedIncrement(&pBlock->nRefs);
    }
    Ref_14103F330(const Ref_14103F330& o) : pBlock(o.pBlock)
    {
        if (pBlock)
            _InterlockedIncrement(&pBlock->nRefs);
    }
    Ref_14103F330(Ref_14103F330&& o) : pBlock(o.pBlock) { o.pBlock = nullptr; }
    ~Ref_14103F330() { Release(); }
    __forceinline void Release()
    {
        Block_14103F330* const p = pBlock;
        if (p && (*(std::atomic<long>*)&p->nRefs)-- == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
    bool IsUnique() const { return pBlock->nRefs == 1; }
};

struct Dims_14103F330
{
    int aSize[3];    // 0x00

    int Count() const { int n = aSize[0]; for (int i = 0; i < 2; ++i) n *= aSize[2 - i]; return n; }
};

inline void* Allocate_14103F330(unsigned long long nSize, unsigned long long nAlign)
{
    return g_0000000141CF8060 ? g_0000000141CF8060(nSize, nAlign, 0) : sub_0000000140771E50(nSize, nAlign, 0);
}

__forceinline Block_14103F330* Make_14103F330(unsigned int nSize)
{
    Block_14103F330* p = (Block_14103F330*)Allocate_14103F330(nSize + 0x2F, 8);
    if (!p) return nullptr;
    p->Init(nSize);
    return p;
}

// 0x000000014103F330
Ref_14103F330 sub_000000014103F330(const Ref_14103F330& tSource, const Dims_14103F330& tDims)
{
    const unsigned int nSize = tDims.Count() * 4;
    Block_14103F330* const pBlock = Make_14103F330(nSize);
    if (!pBlock) return Ref_14103F330();
    Ref_14103F330 tCopy(pBlock);
    unsigned char* p = pBlock->pPayload;
    const unsigned short* pFrom = (const unsigned short*)tSource.pBlock->pPayload;
    unsigned char* const pEnd = p + nSize;
    for (; p < pEnd; p += 4)
    {
        int n = (int)(sub_00000001407942F0(*pFrom) * 256.0f);
        n = n < 0 ? 0 : n > 255 ? 255 : n;
        ++pFrom;
        p[0] = (unsigned char)n;
        p[1] = (unsigned char)n;
        p[2] = (unsigned char)n;
        p[3] = 0xFF;
    }
    return tCopy;
}
