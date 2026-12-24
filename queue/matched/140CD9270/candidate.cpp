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
struct Data_140CD9270
{
    char pad0[8];
    Atomic<long> nCount;                    // 0x08
};

struct Source_140CD9270
{
    char pad00[0x64];
    float fValue;                            // 0x64
    float fSecond;                          // 0x68
    char pad6C[0xA4 - 0x6c];
    unsigned int nSet;                      // 0xA4
    unsigned int nChanged;                  // 0xA8
};

struct Entry_140CD9270
{
    char pad0[8];
    Data_140CD9270* pData;                        // 0x08
    Source_140CD9270* pSource;                    // 0x10
};

// A reference to an entry.
struct EntryRef_140CD9270
{
    Entry_140CD9270* pEntry;

    bool IsEmpty() const { return pEntry->pData ? pEntry->pData->nCount == 0 : true; }
    Source_140CD9270* GetSource() const { return pEntry->pSource; }
};

struct Owner_140CD5180;
struct EntryRef_140CD5180;
bool sub_0000000140CD5180(Owner_140CD5180* pOwner, EntryRef_140CD5180* pRef, int nMode);   // 0x0000000140CD5180

// Sets one value of the entry's source, marks it as set and changed, then has the owner apply it.
// 0x0000000140CD9270
bool sub_0000000140CD9270(Owner_140CD5180* pOwner, EntryRef_140CD9270* pRef, float fValue, float fSecond)
{
    if (!pRef->pEntry || pRef->IsEmpty())
        return false;
    Source_140CD9270* pSource = pRef->GetSource();
    if (!pSource)
        return false;
    // non-original: the store is written as an intrinsic, which keeps it in front of the two flag words
    _mm_store_ss(&pSource->fValue, _mm_set_ss(fValue));
    _mm_store_ss(&pSource->fSecond, _mm_set_ss(fSecond));
    pSource->nSet |= 0x8000;
    pSource->nChanged |= 0x8000;
    return sub_0000000140CD5180(pOwner, (EntryRef_140CD5180*)pRef, 0);
}
