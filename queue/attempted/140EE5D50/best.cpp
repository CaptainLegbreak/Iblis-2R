// Under the object's lock (taken by 0x140EE72F0, released at the end): resets every item (counter, entry flags and
// bounds to max/lowest), then drops the references on all items, empties the list and clears the two state words.
#include <atomic>
union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
    unsigned long long m128_u64[2];
};
union __declspec(intrin_type) __declspec(align(16)) __m128i
{
    char m128i_i8[16];
    long long m128i_i64[2];
};
extern "C" __m128i _mm_cvtsi32_si128(int);
extern "C" __m128 _mm_castsi128_ps(__m128i);
extern "C" float _mm_cvtss_f32(__m128);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

typedef void (*Free_0000000140797EC0)(void* pMemory, int nFlags);
extern Free_0000000140797EC0 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Pool_140EE5D50;
void sub_0000000140EE72F0(Pool_140EE5D50* pThis);   // 0x0000000140EE72F0
// iblis: differs the lock wrapper only uses its first argument; the caller passes nothing in the others

struct alignas(16) D2Vector4Strc
{
    float f[4];
};

namespace
{
// The verified float getters and lane fillers, kept in this unit so the compiler knows which registers they leave
// alone, as LTCG did.
// 0x00000001404B9EB0
__declspec(noinline) float sub_00000001404B9EB0()
{
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(0xFF7FFFFF)));
}

// 0x00000001404B9EC0
__declspec(noinline) float sub_00000001404B9EC0()
{
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(0x7F7FFFFF)));
}

// 0x0000000140E91870
__declspec(noinline) D2Vector4Strc* sub_0000000140E91870(D2Vector4Strc* pResult)
{
    const float fValue = sub_00000001404B9EB0();
    pResult->f[0] = fValue; pResult->f[1] = fValue; pResult->f[2] = fValue; pResult->f[3] = fValue;
    return pResult;
}

// 0x0000000140E91890
__declspec(noinline) D2Vector4Strc* sub_0000000140E91890(D2Vector4Strc* pResult)
{
    const float fValue = sub_00000001404B9EC0();
    pResult->f[0] = fValue; pResult->f[1] = fValue; pResult->f[2] = fValue; pResult->f[3] = fValue;
    return pResult;
}
}

struct Float4_140EE5D50 { float f[4]; };

struct Entry_140EE5D50
{
    char pad00[8];
    int nState;                         // 0x08
    char pad0C[0x0C];
};

struct Item_140EE5D50
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                // 0x08
    int pad0C;
    int nCount;                         // 0x10
    char pad14[0x14];
    Entry_140EE5D50* pEntries;          // 0x28
    unsigned int nEntries;              // 0x30
    char pad34[4];
    Float4_140EE5D50 vMin;              // 0x38
    Float4_140EE5D50 vMax;              // 0x48
};

struct Pool_140EE5D50
{
    char pad00[0x38];
    Item_140EE5D50** ppItems;           // 0x38
    unsigned int nItems;                // 0x40
    char pad44[4];
    CRITICAL_SECTION tLock;             // 0x48
    int nState70;                       // 0x70
    long volatile nState74;             // 0x74
};

inline void Free_140EE5D50(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// 0x0000000140EE5D50
void sub_0000000140EE5D50(Pool_140EE5D50* pThis)
{
    sub_0000000140EE72F0(pThis);
    for (Item_140EE5D50** pp = pThis->ppItems, **ppEnd = pp + pThis->nItems; pp != ppEnd; ++pp)
    {
        Item_140EE5D50* pItem = *pp;
        pItem->nCount = 0;
        for (unsigned int i = 0; i < pItem->nEntries; ++i)
            pItem->pEntries[i].nState = 0;
        D2Vector4Strc tMin;
        pItem->vMin = *(Float4_140EE5D50*)sub_0000000140E91890(&tMin);
        D2Vector4Strc tMax;
        pItem->vMax = *(Float4_140EE5D50*)sub_0000000140E91870(&tMax);
    }
    Item_140EE5D50** ppEnd = pThis->ppItems + pThis->nItems;
    for (long long i = (int)(0 - pThis->nItems); i < 0; ++i)
    {
        Item_140EE5D50* pItem = ppEnd[i];
        if (pItem && ((*(std::atomic<int>*)(&pItem->nRefs))--) == 1)
        {
            pItem->Destroy(0);
            Free_140EE5D50(pItem);
        }
    }
    pThis->nItems = 0;
    _InterlockedExchange(&pThis->nState74, 0);
    pThis->nState70 = 0;
    LeaveCriticalSection(&pThis->tLock);
}
