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
struct Data_140CD8BF0
{
    char pad0[8];
    Atomic<long> nCount;                    // 0x08
};

struct Source_140CD8BF0
{
    char pad00[0x8C];
    float fValue;                           // 0x8C
    char pad90[0xA4 - 0x90];
    unsigned int nSet;                      // 0xA4
    unsigned int nChanged;                  // 0xA8
};

struct Entry_140CD8BF0
{
    char pad0[8];
    Data_140CD8BF0* pData;                        // 0x08
    Source_140CD8BF0* pSource;                    // 0x10
};

// A reference to an entry.
struct EntryRef_140CD8BF0
{
    Entry_140CD8BF0* pEntry;

    bool IsEmpty() const { return pEntry->pData ? pEntry->pData->nCount == 0 : true; }
    Source_140CD8BF0* GetSource() const { return pEntry->pSource; }
};

struct Owner_140CD5180;
struct EntryRef_140CD5180;
bool sub_0000000140CD5180(Owner_140CD5180* pOwner, EntryRef_140CD5180* pRef, int nMode);   // 0x0000000140CD5180

// Limits a value to 0 to 5, sets it on the entry's source, marks it as set and changed, then has the owner apply it.
// 0x0000000140CD8BF0
bool sub_0000000140CD8BF0(Owner_140CD5180* pOwner, EntryRef_140CD8BF0* pRef, float fValue)
{
    if (!pRef->pEntry || pRef->IsEmpty())
        return false;
    Source_140CD8BF0* pSource = pRef->GetSource();
    if (!pSource)
        return false;
    const float fKept = fValue;
    if (0.0f > fValue || fValue > 5.0f)
    {
        const float fHigh = 5.0f;
        if (0.0f > fValue)
        {
            fValue = 0.0f;
        }
        else
        {
        // non-original: the chosen value is read through a volatile pointer, which keeps the choice between addresses
        const volatile float* pChosen = fValue > 5.0f ? &fHigh : &fKept;
            fValue = *pChosen;
        }
    }
    // non-original: the store is written as an intrinsic, which keeps it in front of the two flag words
    _mm_store_ss(&pSource->fValue, _mm_set_ss(fValue));
    pSource->nSet |= 0x400;
    pSource->nChanged |= 0x400;
    return sub_0000000140CD5180(pOwner, (EntryRef_140CD5180*)pRef, 0);
}
