#include <xmmintrin.h>

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// std::atomic as the compiler sees it: a plain access and a barrier the compiler may not move memory accesses across.
template<class T> struct Atomic
{
    T tValue;

    __forceinline operator T() const
    {
        _ReadWriteBarrier();
        const T t = tValue;
        _ReadWriteBarrier();
        return t;
    }
    __forceinline T operator=(T t)
    {
        _ReadWriteBarrier();
        tValue = t;
        _ReadWriteBarrier();
        return t;
    }
    __forceinline T volatile* operator&() { return &tValue; }
    __forceinline T const volatile* operator&() const { return &tValue; }
};
struct Data_140CD9200
{
    char pad0[8];
    Atomic<long> nCount;                    // 0x08
};

struct Source_140CD9200
{
    char pad00[0x58];
    float fX;                               // 0x58
    float fY;                               // 0x5c
    float fZ;                               // 0x60
    char pad64[0xA4 - 0x64];
    unsigned int nSet;                      // 0xA4
    unsigned int nChanged;                  // 0xA8
};

struct Entry_140CD9200
{
    char pad0[8];
    Data_140CD9200* pData;                        // 0x08
    Source_140CD9200* pSource;                    // 0x10
};

// A reference to an entry.
struct EntryRef_140CD9200
{
    Entry_140CD9200* pEntry;

    bool IsEmpty() const { return pEntry->pData ? pEntry->pData->nCount == 0 : true; }
    Source_140CD9200* GetSource() const { return pEntry->pSource; }
};

struct Owner_140CD5180;
struct EntryRef_140CD5180;
bool sub_0000000140CD5180(Owner_140CD5180* pOwner, EntryRef_140CD5180* pRef, int nMode);   // 0x0000000140CD5180

// Sets three values of the entry's source, marks them as set and changed, then has the owner apply them.
// 0x0000000140CD9200
bool sub_0000000140CD9200(Owner_140CD5180* pOwner, EntryRef_140CD9200* pRef, float fX, float fY, float fZ)
{
    if (!pRef->pEntry || pRef->IsEmpty())
        return false;
    Source_140CD9200* pSource = pRef->GetSource();
    if (!pSource)
        return false;
    // non-original: the store is written as an intrinsic, which keeps it in front of the two flag words
    pSource->fX = fX;
    pSource->fZ = fZ;
    _mm_store_ss(&pSource->fY, _mm_set_ss(fY));
    pSource->nSet |= 0x4000;
    pSource->nChanged |= 0x4000;
    return sub_0000000140CD5180(pOwner, (EntryRef_140CD5180*)pRef, 0);
}
