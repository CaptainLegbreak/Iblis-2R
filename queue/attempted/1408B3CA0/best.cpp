// iblis: std:c++17
// Marks or clears a component on the entities of a view, one per byte of each block's list, and returns the bounds of the blocks.
#include <vector>
#include <xmmintrin.h>
#include <float.h>

extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
#pragma intrinsic(_InterlockedExchangeAdd16)

struct Registry_1408B3CA0;

struct Listener_1408B3CA0
{
    void (*pfnCall)(const void* pContext, Registry_1408B3CA0* pRegistry, unsigned int nEntity);   // 0x00
    const void* pContext;                                                                       // 0x08
};

class Pool_1408B3CA0
{
public:
    virtual void Slot0();
    virtual void SwapAndPop(unsigned int nPosition);

    std::vector<unsigned int*> aSparse;             // 0x08
    std::vector<unsigned int> aPacked;              // 0x20
    std::vector<Listener_1408B3CA0> aOnConstruct;   // 0x38
    std::vector<Listener_1408B3CA0> aOnDestroy;     // 0x50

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
    unsigned long long RemoveIf(Registry_1408B3CA0* pRegistry, unsigned int nEntity)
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

struct SetIterator_1408B3CA0
{
    const std::vector<unsigned int>* pPacked;       // 0x00
    long long nIndex;                               // 0x08

    unsigned int operator*() const { return (*pPacked)[nIndex - 1]; }
    SetIterator_1408B3CA0& operator++() { return --nIndex, *this; }
    bool operator==(const SetIterator_1408B3CA0& o) const { return o.nIndex == nIndex; }
    bool operator!=(const SetIterator_1408B3CA0& o) const { return !(*this == o); }
};

// EnTT's basic_view::iterator, written out.
struct Iterator_1408B3CA0
{
    SetIterator_1408B3CA0 first;                    // 0x00
    SetIterator_1408B3CA0 last;                     // 0x10
    SetIterator_1408B3CA0 it;                       // 0x20
    void* pUnchecked;                               // 0x30
    const Pool_1408B3CA0* pFilter;                  // 0x38

    bool Valid() const { const unsigned int nEntity = *it; return !pFilter->Contains(nEntity); }
    unsigned int operator*() const { return *it; }
    Iterator_1408B3CA0& operator++() { while (++it != last && !Valid()); return *this; }
};

struct View_1408B3CA0
{
    Pool_1408B3CA0* pPool;                          // 0x00
    const Pool_1408B3CA0* pFilter;                  // 0x08
    mutable const Pool_1408B3CA0* pView;            // 0x10

    View_1408B3CA0(Pool_1408B3CA0& tPool, const Pool_1408B3CA0& tFilter) : pPool(&tPool), pFilter(&tFilter), pView(&tPool) {}

    __declspec(noalias) Iterator_1408B3CA0 sub_00000001408B56A0() const;   // 0x00000001408B56A0
};

struct Flags_1408B3CA0
{
    const unsigned char* pData;
    unsigned long long nCount;
    const unsigned char* begin() const { return pData; }
    const unsigned char* end() const { return pData + nCount; }
};

struct SharedBlock_1408B3CA0
{
    void* pVtbl;                                    // 0x00
    char aUnk08[0x20];
    short volatile nRefs;                           // 0x28
    char aUnk2A[0x16];
    __m128 vMin;                                    // 0x40
    __m128 vMax;                                    // 0x50
    union { struct { const unsigned char* pFlags; unsigned long long nFlags; }; Flags_1408B3CA0 tFlags; };   // 0x60
};

struct SharedPointer_1408B3CA0
{
    SharedBlock_1408B3CA0* pBlock;

    SharedPointer_1408B3CA0(const SharedPointer_1408B3CA0& o) : pBlock(o.pBlock) { if (pBlock) _InterlockedExchangeAdd16(&pBlock->nRefs, 1); }
    ~SharedPointer_1408B3CA0();   // 0x00000001408B31C1
};

struct Blocks_1408B3CA0
{
    SharedPointer_1408B3CA0* pData;                 // 0x00
    unsigned long long nCount;                      // 0x08

    SharedPointer_1408B3CA0* begin() { return pData; }
    SharedPointer_1408B3CA0* end() { return pData + nCount; }
    void Clear();
};

struct Pools_1408B3CA0;
Pools_1408B3CA0* sub_00000001407C14D0();   // 0x00000001407C14D0
void sub_000000014061CB20(Pools_1408B3CA0* pPools, SharedPointer_1408B3CA0 tBlock);   // 0x000000014061CB20
void sub_00000001408B50C0(SharedPointer_1408B3CA0* pFirst, SharedPointer_1408B3CA0* pLast);   // 0x00000001408B50C0
void sub_00000001408B4060(Registry_1408B3CA0* pRegistry, unsigned int nEntity);   // 0x00000001408B4060

struct Registry_1408B3CA0
{
    Pool_1408B3CA0& sub_000000014058DDA0();   // 0x000000014058DDA0
    Pool_1408B3CA0& sub_00000001405A94B0();   // 0x00000001405A94B0
    Pool_1408B3CA0& sub_00000001405ABD60();   // 0x00000001405ABD60

    View_1408B3CA0 View()
    {
        Pool_1408B3CA0& tPool = sub_000000014058DDA0();
        return View_1408B3CA0(tPool, sub_00000001405A94B0());
    }
};

inline void Blocks_1408B3CA0::Clear() { sub_00000001408B50C0(begin(), end()); nCount = 0; }

struct Vector3_1408B3CA0
{
    float x;
    float y;
    float z;
};
inline Vector3_1408B3CA0 ToVector3(const __m128& v) { Vector3_1408B3CA0 r = { v.m128_f32[0], v.m128_f32[1], v.m128_f32[2] }; return r; }

struct Bounds_1408B3CA0
{
    Vector3_1408B3CA0 vMax;                         // 0x00
    Vector3_1408B3CA0 vMin;                         // 0x0C
};

static __forceinline Bounds_1408B3CA0 Inner(Registry_1408B3CA0* pRegistry, Blocks_1408B3CA0* pBlocks)
{
    Pools_1408B3CA0* pPools = sub_00000001407C14D0();
    View_1408B3CA0 tView = pRegistry->View();
    Iterator_1408B3CA0 tIt = tView.sub_00000001408B56A0();
    __m128 vMin = _mm_set1_ps(FLT_MAX);
    __m128 vMax = _mm_set1_ps(-FLT_MAX);
    for (SharedPointer_1408B3CA0& tBlock : *pBlocks)
    {
        sub_000000014061CB20(pPools, tBlock);
        for (const unsigned char *p = tBlock.pBlock->pFlags, *pEnd = p + tBlock.pBlock->nFlags; p != pEnd; ++p) if (const unsigned char& nFlag = *p; true)
        {
            if (nFlag) { const unsigned int nEntity = *tIt; pRegistry->sub_00000001405ABD60().RemoveIf(pRegistry, nEntity); } else sub_00000001408B4060(pRegistry, *tIt); ++tIt;
        }
        vMin = _mm_min_ps(vMin, tBlock.pBlock->vMin);
        vMax = _mm_max_ps(vMax, tBlock.pBlock->vMax);
    }
    pBlocks->Clear();
    const Vector3_1408B3CA0 a = ToVector3(vMax); const Vector3_1408B3CA0 b = ToVector3(vMin); Bounds_1408B3CA0 t = { a, b }; return t;
}
// 0x00000001408B3CA0
Bounds_1408B3CA0 sub_00000001408B3CA0(Registry_1408B3CA0* pRegistry, Blocks_1408B3CA0* pBlocks, void*)
{
    return Inner(pRegistry, pBlocks);
}


