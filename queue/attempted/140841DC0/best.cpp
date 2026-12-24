// iblis: std:c++17
// Marks or clears a component on the entities of a view, one per byte of each block's list, and returns the bounds of the blocks.
#include <vector>
#include <xmmintrin.h>
#include <float.h>

extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
#pragma intrinsic(_InterlockedExchangeAdd16)

struct Registry_140841DC0;

struct Listener_140841DC0
{
    void (*pfnCall)(const void* pContext, Registry_140841DC0* pRegistry, unsigned int nEntity);   // 0x00
    const void* pContext;                                                                       // 0x08
};

class Pool_140841DC0
{
public:
    virtual void Slot0();
    virtual void SwapAndPop(unsigned int nPosition);

    std::vector<unsigned int*> aSparse;             // 0x08
    std::vector<unsigned int> aPacked;              // 0x20
    std::vector<Listener_140841DC0> aOnConstruct;   // 0x38
    std::vector<Listener_140841DC0> aOnDestroy;     // 0x50

    static unsigned long long Page(unsigned int nEntity) { return (nEntity & 0xFFFFF) >> 8; }
    static unsigned long long Offset(unsigned int nEntity) { return nEntity & 0xFF; }

    bool Contains(unsigned int nEntity) const
    {
        const unsigned long long nPage = Page(nEntity);
        return nPage < aSparse.size() && aSparse[nPage] && (aSparse[nPage][Offset(nEntity)] & 0xFFFFF) != 0xFFFFF;
    }
    void Erase(unsigned int nEntity)
    {
        unsigned int& nSlot = aSparse[Page(nEntity)][Offset(nEntity)];
        const unsigned int nPosition = nSlot;
        const unsigned int nLast = aPacked.back();
        unsigned int& nOther = aSparse[Page(nLast)][Offset(nLast)];
        nOther = (unsigned int)nPosition;
        aPacked[nPosition] = nLast;
        nSlot = 0xFFFFF;
        aPacked.pop_back();
        SwapAndPop(nPosition);
    }
    unsigned long long RemoveIf(Registry_140841DC0* pRegistry, unsigned int nEntity)
    {
        if (Contains(nEntity))
        {
            for (auto&& tListener : aOnDestroy)
                tListener.pfnCall(tListener.pContext, pRegistry, nEntity);
            Erase(nEntity);
            return 1;
        }
        return 0;
    }
};

struct SetIterator_140841DC0
{
    const std::vector<unsigned int>* pPacked;       // 0x00
    long long nIndex;                               // 0x08

    unsigned int operator*() const { return (*pPacked)[nIndex - 1]; }
    SetIterator_140841DC0& operator++() { return --nIndex, *this; }
    bool operator==(const SetIterator_140841DC0& o) const { return o.nIndex == nIndex; }
    bool operator!=(const SetIterator_140841DC0& o) const { return !(*this == o); }
};

// EnTT's basic_view::iterator, written out.
struct Iterator_140841DC0
{
    SetIterator_140841DC0 first;                    // 0x00
    SetIterator_140841DC0 last;                     // 0x10
    SetIterator_140841DC0 it;                       // 0x20
    void* pUnchecked;                               // 0x30
    const Pool_140841DC0* pFilter;                  // 0x38

    bool Valid() const { const unsigned int nEntity = *it; return !pFilter->Contains(nEntity); }
    unsigned int operator*() const { return *it; }
    Iterator_140841DC0& operator++() { while (++it != last && !Valid()); return *this; }
};

struct View_140841DC0
{
    Pool_140841DC0* pPool;                          // 0x00
    const Pool_140841DC0* pFilter;                  // 0x08
    mutable const Pool_140841DC0* pView;            // 0x10

    View_140841DC0(Pool_140841DC0& tPool, const Pool_140841DC0& tFilter) : pPool(&tPool), pFilter(&tFilter), pView(&tPool) {}

    __declspec(noalias) Iterator_140841DC0 sub_00000001408442A0() const;   // 0x00000001408442A0
};

struct Flags_140841DC0
{
    const unsigned char* pData;
    unsigned long long nCount;
    const unsigned char* begin() const { return pData; }
    const unsigned char* end() const { return pData + nCount; }
};

struct SharedBlock_140841DC0
{
    void* pVtbl;                                    // 0x00
    char aUnk08[0x20];
    short volatile nRefs;                           // 0x28
    char aUnk2A[0x16];
    __m128 vMin;                                    // 0x40
    __m128 vMax;                                    // 0x50
    union { struct { const unsigned char* pFlags; unsigned long long nFlags; }; Flags_140841DC0 tFlags; };   // 0x60
};

struct SharedPointer_140841DC0
{
    SharedBlock_140841DC0* pBlock;

    SharedPointer_140841DC0(const SharedPointer_140841DC0& o) : pBlock(o.pBlock) { if (pBlock) _InterlockedExchangeAdd16(&pBlock->nRefs, 1); }
    ~SharedPointer_140841DC0();   // 0x00000001408B31C1
};

struct Blocks_140841DC0
{
    SharedPointer_140841DC0* pData;                 // 0x00
    unsigned long long nCount;                      // 0x08

    SharedPointer_140841DC0* begin() { return pData; }
    SharedPointer_140841DC0* end() { return pData + nCount; }
    void Clear();
};

struct Pools_140841DC0;
Pools_140841DC0* sub_0000000140750C80();   // 0x0000000140750C80
void sub_00000001405AD340(Pools_140841DC0* pPools, SharedPointer_140841DC0 tBlock);   // 0x00000001405AD340
void sub_0000000140843CC0(SharedPointer_140841DC0* pFirst, SharedPointer_140841DC0* pLast);   // 0x0000000140843CC0
void sub_0000000140842180(Registry_140841DC0* pRegistry, unsigned int nEntity);   // 0x0000000140842180

struct Registry_140841DC0
{
    Pool_140841DC0& sub_000000014051F3D0();   // 0x000000014051F3D0
    Pool_140841DC0& sub_000000014053A990();   // 0x000000014053A990
    Pool_140841DC0& sub_000000014053AD70();   // 0x000000014053AD70

    View_140841DC0 View()
    {
        Pool_140841DC0& tPool = sub_000000014051F3D0();
        return View_140841DC0(tPool, sub_000000014053A990());
    }
};

inline void Blocks_140841DC0::Clear() { sub_0000000140843CC0(begin(), end()); nCount = 0; }

struct Vector3_140841DC0
{
    float x;
    float y;
    float z;
};
inline Vector3_140841DC0 ToVector3(const __m128& v) { Vector3_140841DC0 r = { v.m128_f32[0], v.m128_f32[1], v.m128_f32[2] }; return r; }

struct Bounds_140841DC0
{
    Vector3_140841DC0 vMax;                         // 0x00
    Vector3_140841DC0 vMin;                         // 0x0C
};

static __forceinline Bounds_140841DC0 Inner(Registry_140841DC0* pRegistry, Blocks_140841DC0* pBlocks)
{
    Pools_140841DC0* pPools = sub_0000000140750C80();
    View_140841DC0 tView = pRegistry->View();
    Iterator_140841DC0 tIt = tView.sub_00000001408442A0();
    __m128 vMin = _mm_set1_ps(FLT_MAX);
    __m128 vMax = _mm_set1_ps(-FLT_MAX);
    for (SharedPointer_140841DC0& tBlock : *pBlocks)
    {
        sub_00000001405AD340(pPools, tBlock);
        for (const unsigned char *p = tBlock.pBlock->pFlags, *pEnd = p + tBlock.pBlock->nFlags; p != pEnd; ++p) if (const unsigned char& nFlag = *p; true)
        {
            if (nFlag) { const unsigned int nEntity = *tIt; pRegistry->sub_000000014053AD70().RemoveIf(pRegistry, nEntity); } else sub_0000000140842180(pRegistry, *tIt); ++tIt;
        }
        vMin = _mm_min_ps(vMin, tBlock.pBlock->vMin);
        vMax = _mm_max_ps(vMax, tBlock.pBlock->vMax);
    }
    pBlocks->Clear();
    const Vector3_140841DC0 a = ToVector3(vMax); const Vector3_140841DC0 b = ToVector3(vMin); Bounds_140841DC0 t = { a, b }; return t;
}
// 0x0000000140841DC0
Bounds_140841DC0 sub_0000000140841DC0(Registry_140841DC0* pRegistry, Blocks_140841DC0* pBlocks, void*)
{
    return Inner(pRegistry, pBlocks);
}


