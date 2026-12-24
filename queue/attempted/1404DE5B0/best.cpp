#include <intrin.h>


template<class T> struct ArgClass_E { T n; __forceinline ArgClass_E(const ArgClass_E& o) : n(o.n) {} };
template<class T> __forceinline T ArgCopy_E(const T& r) { return ArgClass_E<T>((const ArgClass_E<T>&)r).n; }
template<class T> __forceinline T ArgValue_E(T v) { return v; }
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
template<class T> __forceinline T SampleA_E(const T& r) { const T n = r; _ReadWriteBarrier(); return n; }
template<class T> __forceinline T SampleB_E(const T& r) { _ReadWriteBarrier(); return r; }
struct RefCount_1404DECC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                // 0x08
    volatile long nWeaks;               // 0x0C
};

static __forceinline bool IncrementIfNonZero_1404DECC0(RefCount_1404DECC0* pRep)
{
    long nUses = pRep->nUses;
    while (nUses != 0)
    {
        long nOld = _InterlockedCompareExchange(&pRep->nUses, nUses + 1, nUses);
        if (nOld == nUses)
            return true;
        nUses = nOld;
    }
    return false;
}

struct Shared_1404DECC0
{
    void* pObject;                      // 0x00
    RefCount_1404DECC0* pRep;           // 0x08

    __forceinline Shared_1404DECC0(const Shared_1404DECC0& tOther)
    {
        RefCount_1404DECC0* pCount = tOther.pRep;
        pObject = tOther.pObject;
        pRep = pCount;
        if (pCount && !IncrementIfNonZero_1404DECC0(pCount))
            pObject = nullptr;
    }
    __forceinline ~Shared_1404DECC0()
    {
        RefCount_1404DECC0* pCount = pRep;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

template <class T> struct SharedRef;
struct Target;
void sub_0000000140512080(Shared_1404DECC0 tTarget, Par_E<void*> pProperty, float tValue);   // 0x0000000140512080
// iblis: differs the argument is passed as a small class
// iblis: differs the same shared reference under the name its other caller uses
void sub_0000000140512200(Shared_1404DECC0 tTarget, long** pChannel, int nRank);   // 0x0000000140512200
extern char g_0000000141D27808[];   // 0x0000000141D27808
extern long* g_0000000141D276D0;   // 0x0000000141D276D0

struct Data_1404DE5B0
{
    char unk0x00[0x3C];
    unsigned int nPacked;                   // 0x3C
    unsigned int dwFlags;                   // 0x40
};
struct Unit_1404DE5B0
{
    int nType;                              // 0x00
    char unk0x04[0xC];
    Data_1404DE5B0* pData;                  // 0x10
};
static __forceinline unsigned int GetPacked(const Data_1404DE5B0* pData) { return pData ? pData->nPacked : 0; }
struct Bytes_1404DE5B0
{
    signed char a[4];
};
static __forceinline Bytes_1404DE5B0 GetBytes(const Data_1404DE5B0* pData)
{
    Bytes_1404DE5B0 t;
    *(unsigned int*)&t = pData ? pData->nPacked : 0;
    return t;
}
static __forceinline const float& Clamp(const float& f, const float& fLow, const float& fHigh) { return f < fLow ? fLow : (fHigh < f ? fHigh : f); }
static __forceinline unsigned int Min(unsigned int a, unsigned int b) { return a < b ? a : b; }

// Posts how far along the object is (0 to 1) and its rank for the entity the event names.
// 0x00000001404DE5B0
void sub_00000001404DE5B0(void* pThis, Shared_1404DECC0 tTarget, void* pSource, Unit_1404DE5B0* pUnit)
{
    if (!pSource || !pUnit || 3 != pUnit->nType)
        return;
    Data_1404DE5B0* const pData = pUnit->pData;
    if (!pData || !(pData->dwFlags & 0x10000))
        return;
    const Bytes_1404DE5B0 tPacked = GetBytes(pData);
    const unsigned int nCurrent = tPacked.a[0];
    struct W_nSteps_7 { unsigned int v; }; W_nSteps_7 w_nSteps; w_nSteps.v = tPacked.a[1];
    int nRank; nRank = tPacked.a[3];
    if (nCurrent > w_nSteps.v * 2 + 1)
        return;
    float fValue = 0.0f;
    if (nCurrent)
    {
        const unsigned int nDone = Min((nCurrent + 1) / 2, w_nSteps.v);
        const float fScale = (nCurrent & 1) ? 0.5f : 1.0f;
        float& fHigh = *(float*)&pThis;
        fHigh = 1.0f;
        const float f = (float)nDone / (float)w_nSteps.v * fScale;
        fValue = Clamp(f, 0.5f, fHigh);
    }
    sub_0000000140512080(tTarget, g_0000000141D27808, fValue);
    sub_0000000140512200(tTarget, &g_0000000141D276D0, nRank);
}
