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
struct Data_140D5C900
{
    char pad0[8];
    Atomic<long> nCount;                    // 0x08
};

struct Source_140D5C900
{
    char pad00[0xc];
    float fValue;                            // 0xc
    char pad10[0xA4 - 0x10];
    unsigned int nSet;                      // 0xA4
    unsigned int nChanged;                  // 0xA8
};

struct Entry_140D5C900
{
    char pad0[8];
    Data_140D5C900* pData;                        // 0x08
    Source_140D5C900* pSource;                    // 0x10
};

// A reference to an entry.
struct EntryRef_140D5C900
{
    Entry_140D5C900* pEntry;

    bool IsEmpty() const { return pEntry->pData ? pEntry->pData->nCount == 0 : true; }
    Source_140D5C900* GetSource() const { return pEntry->pSource; }
};

struct Owner_140D593E0;
struct EntryRef_140D593E0;
bool sub_0000000140D593E0(Owner_140D593E0* pOwner, EntryRef_140D593E0* pRef, int nMode);   // 0x0000000140D593E0

// Sets one value of the entry's source, marks it as set and changed, then has the owner apply it.
// 0x0000000140D5C900
bool sub_0000000140D5C900(Owner_140D593E0* pOwner, EntryRef_140D5C900* pRef, float fValue)
{
    if (!pRef->pEntry || pRef->IsEmpty())
        return false;
    Source_140D5C900* pSource = pRef->GetSource();
    if (!pSource)
        return false;
    // non-original: the store is written as an intrinsic, which keeps it in front of the two flag words
    _mm_store_ss(&pSource->fValue, _mm_set_ss(fValue));
    pSource->nSet |= 0x80;
    pSource->nChanged |= 0x80;
    return sub_0000000140D593E0(pOwner, (EntryRef_140D593E0*)pRef, 0);
}
