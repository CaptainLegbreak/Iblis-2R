#include <intrin.h>


template<class T> struct ArgClass_E { T n; __forceinline ArgClass_E(const ArgClass_E& o) : n(o.n) {} };
template<class T> __forceinline T ArgCopy_E(const T& r) { return ArgClass_E<T>((const ArgClass_E<T>&)r).n; }
template<class T> __forceinline T ArgValue_E(T v) { return v; }
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
template<class T> __forceinline T SampleA_E(const T& r) { const T n = r; _ReadWriteBarrier(); return n; }
template<class T> __forceinline T SampleB_E(const T& r) { _ReadWriteBarrier(); return r; }
struct RefCount_14054D570
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                // 0x08
    volatile long nWeaks;               // 0x0C
};

static __forceinline bool IncrementIfNonZero_14054D570(RefCount_14054D570* pRep)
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

struct Shared_14054D570
{
    void* pObject;                      // 0x00
    RefCount_14054D570* pRep;           // 0x08

    __forceinline Shared_14054D570(const Shared_14054D570& tOther)
    {
        RefCount_14054D570* pCount = tOther.pRep;
        pObject = tOther.pObject;
        pRep = pCount;
        if (pCount && !IncrementIfNonZero_14054D570(pCount))
            pObject = nullptr;
    }
    __forceinline ~Shared_14054D570()
    {
        RefCount_14054D570* pCount = pRep;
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
void sub_0000000140580A90(Shared_14054D570 tTarget, Par_E<void*> pProperty, float tValue);   // 0x0000000140580A90
// iblis: differs the argument is passed as a small class
// iblis: differs the same shared reference under the name its other caller uses
void sub_0000000140580C10(Shared_14054D570 tTarget, long** pChannel, int nRank);   // 0x0000000140580C10
extern char g_0000000141E16A88[];   // 0x0000000141E16A88
extern long* g_0000000141E16950;   // 0x0000000141E16950

struct Data_14054CE30
{
    char unk0x00[0x3C];
    unsigned int nPacked;                   // 0x3C
    unsigned int dwFlags;                   // 0x40
};
struct Unit_14054CE30
{
    int nType;                              // 0x00
    char unk0x04[0xC];
    Data_14054CE30* pData;                  // 0x10
};
static __forceinline unsigned int GetPacked(const Data_14054CE30* pData) { return pData ? pData->nPacked : 0; }
struct Bytes_14054CE30
{
    signed char a[4];
};
static __forceinline Bytes_14054CE30 GetBytes(const Data_14054CE30* pData)
{
    Bytes_14054CE30 t;
    *(unsigned int*)&t = pData ? pData->nPacked : 0;
    return t;
}
static __forceinline const float& Clamp(const float& f, const float& fLow, const float& fHigh) { return f < fLow ? fLow : (fHigh < f ? fHigh : f); }
static __forceinline unsigned int Min(unsigned int a, unsigned int b) { return a < b ? a : b; }

// Posts how far along the object is (0 to 1) and its rank for the entity the event names.
// 0x000000014054CE30
void sub_000000014054CE30(void* pThis, Shared_14054D570 tTarget, void* pSource, Unit_14054CE30* pUnit)
{
    if (!pSource || !pUnit || 3 != pUnit->nType)
        return;
    Data_14054CE30* const pData = pUnit->pData;
    if (!pData || !(pData->dwFlags & 0x10000))
        return;
    const Bytes_14054CE30 tPacked = GetBytes(pData);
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
    sub_0000000140580A90(tTarget, g_0000000141E16A88, fValue);
    sub_0000000140580C10(tTarget, &g_0000000141E16950, nRank);
}
