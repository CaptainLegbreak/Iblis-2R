// Not original: the _ReadWriteBarrier() calls in the code make no instructions; they keep its stores and loads in the original's order.
#include <xmmintrin.h>
template<class T> struct AtS { T* b; __forceinline T& operator[](unsigned long long i) const { return b[i]; } };
template<class T, class I> __forceinline T& AtA(T* p, I i) { AtS<T> s; s.b = p; const AtS<T>& r = s; return r[(long long)i]; }
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Empties a paged table: every used slot of every page goes back to the free list, the cached ranges and the counters are
// reset and the bounds become empty.
extern int g_0000000141D38140;   // 0x0000000141D38140

struct Buffer_1407ED9C0
{
    unsigned int* pData;                    // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_00000001407E47E0(Buffer_1407ED9C0* pArray, unsigned int nCount);   // 0x00000001407E47E0

struct Array_141078DE0 : Buffer_1407ED9C0
{
    static __forceinline unsigned int GetGrown(unsigned int nCount)
    {
        return nCount == 0 ? nCount + 8 : nCount + 8 + nCount / 2;
    }
    __forceinline unsigned int* AddUninitialized()
    {
        const unsigned int nIndex = nSize;
        unsigned int o_nNew = nIndex + 1;
        unsigned int& nNew = o_nNew;
        if (nIndex >= nCapacity)
        {
            const unsigned int nGrown = GetGrown(nNew);
            if (nGrown < nNew || !sub_00000001407E47E0(this, nGrown))
                return nullptr;
        }
        nSize = nNew;
        return &pData[nIndex];
    }
    __forceinline bool PushBack(unsigned int nValue)
    {
        unsigned int* pValue = AddUninitialized();
        if (!pValue)
            return false;
        *pValue = nValue;
        return true;
    }
};

struct Slot_141078DE0
{
    int nId;                                // 0x00
    int n04;                                // 0x04
};
struct alignas(16) Vector4_141078DE0
{
    float a[4];
};
struct Range_141078DE0
{
    int a[4];
};
struct Counter_141078DE0
{
    void* p00;                              // 0x00
    int nCount;                             // 0x08
    int n0C;                                // 0x0C
};
struct Bounds_141078DE0
{
    float aMin[4];                          // 0x00
    float aMax[4];                          // 0x10
};
extern const Vector4_141078DE0 g_00000001418232B0;   // 0x00000001418232B0
extern const Vector4_141078DE0 g_0000000141823380;   // 0x0000000141823380
extern Range_141078DE0 g_0000000141D38348;   // 0x0000000141D38348

struct Table_141078DE0
{
    void* pVtbl;                            // 0x00
    Bounds_141078DE0 tBounds;               // 0x08
    Slot_141078DE0** pPages;                // 0x28
    unsigned int n30;                       // 0x30
    unsigned int n34;                       // 0x34
    unsigned int nPages;                    // 0x38
    unsigned int n3C;                       // 0x3C
    unsigned int nUsed;                     // 0x40
    unsigned int n44;                       // 0x44
    Array_141078DE0 aFree;                  // 0x48
    Range_141078DE0* pRanges;               // 0x58
    unsigned int nRanges;                   // 0x60
    unsigned int nUsedRanges;               // 0x64
    Counter_141078DE0* pCounters;           // 0x68
    unsigned int n70;                       // 0x70
    unsigned int n74;                       // 0x74
    unsigned int nCounters;                 // 0x78

    void sub_0000000141078DE0();
};

// 0x0000000141078DE0
void Table_141078DE0::sub_0000000141078DE0()
{
    if (nUsed != 0)
    {
        const unsigned int nCount = nPages;
        for (unsigned int nPage = 0; nPage < nCount; ++nPage)
        {
            Slot_141078DE0* pSlots = AtA(pPages, nPage);
            for (unsigned int i = 0; i < 0x80; ++i)
            {
                if (pSlots[i].nId != g_0000000141D38140)
                {
                    pSlots[i].nId = g_0000000141D38140;
                    struct W_nSlot_5 { unsigned int v; }; W_nSlot_5 w_nSlot; w_nSlot.v = nPage * 0x80 + i;
                    aFree.PushBack(w_nSlot.v);
                }
            }
        }
        nUsed = 0;
    }
    if (nUsedRanges != 0)
    {
        for (unsigned int i = 0; i < nRanges; ++i)
            pRanges[i] = g_0000000141D38348;
        nUsedRanges = 0;
    }
    const __m128 vMin = _mm_load_ps(g_00000001418232B0.a);
    const __m128 vMax = _mm_load_ps(g_0000000141823380.a);
    _ReadWriteBarrier();
    const unsigned int nReset = nCounters;
    _mm_storeu_ps(tBounds.aMin, vMin);
    _mm_storeu_ps(tBounds.aMax, vMax);
    if (nReset != 0)
    {
        for (unsigned int i = 0; i < nCounters; ++i)
            pCounters[i].nCount = 0;
        nCounters = 0;
    }
}
