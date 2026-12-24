// Not original: the _ReadWriteBarrier() calls in the code make no instructions; they keep its stores and loads in the original's order.
#include <xmmintrin.h>
template<class T> struct AtS { T* b; __forceinline T& operator[](unsigned long long i) const { return b[i]; } };
template<class T, class I> __forceinline T& AtA(T* p, I i) { AtS<T> s; s.b = p; const AtS<T>& r = s; return r[(long long)i]; }
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Empties a paged table: every used slot of every page goes back to the free list, the cached ranges and the counters are
// reset and the bounds become empty.
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Buffer_14077C8A0
{
    unsigned int* pData;                    // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_00000001407736C0(Buffer_14077C8A0* pArray, unsigned int nCount);   // 0x00000001407736C0

struct Array_140FF4B10 : Buffer_14077C8A0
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
            if (nGrown < nNew || !sub_00000001407736C0(this, nGrown))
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

struct Slot_140FF4B10
{
    int nId;                                // 0x00
    int n04;                                // 0x04
};
struct alignas(16) Vector4_140FF4B10
{
    float a[4];
};
struct Range_140FF4B10
{
    int a[4];
};
struct Counter_140FF4B10
{
    void* p00;                              // 0x00
    int nCount;                             // 0x08
    int n0C;                                // 0x0C
};
struct Bounds_140FF4B10
{
    float aMin[4];                          // 0x00
    float aMax[4];                          // 0x10
};
extern const Vector4_140FF4B10 g_00000001417365F0;   // 0x00000001417365F0
extern const Vector4_140FF4B10 g_00000001417366C0;   // 0x00000001417366C0
extern Range_140FF4B10 g_0000000141C49168;   // 0x0000000141C49168

struct Table_140FF4B10
{
    void* pVtbl;                            // 0x00
    Bounds_140FF4B10 tBounds;               // 0x08
    Slot_140FF4B10** pPages;                // 0x28
    unsigned int n30;                       // 0x30
    unsigned int n34;                       // 0x34
    unsigned int nPages;                    // 0x38
    unsigned int n3C;                       // 0x3C
    unsigned int nUsed;                     // 0x40
    unsigned int n44;                       // 0x44
    Array_140FF4B10 aFree;                  // 0x48
    Range_140FF4B10* pRanges;               // 0x58
    unsigned int nRanges;                   // 0x60
    unsigned int nUsedRanges;               // 0x64
    Counter_140FF4B10* pCounters;           // 0x68
    unsigned int n70;                       // 0x70
    unsigned int n74;                       // 0x74
    unsigned int nCounters;                 // 0x78

    void sub_0000000140FF4B10();
};

// 0x0000000140FF4B10
void Table_140FF4B10::sub_0000000140FF4B10()
{
    if (nUsed != 0)
    {
        const unsigned int nCount = nPages;
        for (unsigned int nPage = 0; nPage < nCount; ++nPage)
        {
            Slot_140FF4B10* pSlots = AtA(pPages, nPage);
            for (unsigned int i = 0; i < 0x80; ++i)
            {
                if (pSlots[i].nId != g_0000000141C48F60)
                {
                    pSlots[i].nId = g_0000000141C48F60;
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
            pRanges[i] = g_0000000141C49168;
        nUsedRanges = 0;
    }
    const __m128 vMin = _mm_load_ps(g_00000001417365F0.a);
    const __m128 vMax = _mm_load_ps(g_00000001417366C0.a);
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
