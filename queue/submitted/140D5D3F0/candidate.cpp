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
struct Data_140D5D3F0
{
    char pad0[8];
    Atomic<long> nCount;                    // 0x08
};

struct Source_140D5D3F0
{
    char pad00[0x4c];
    float fX;                               // 0x4c
    float fY;                               // 0x50
    float fZ;                               // 0x54
    char pad58[0xA4 - 0x58];
    unsigned int nSet;                      // 0xA4
    unsigned int nChanged;                  // 0xA8
};

struct Entry_140D5D3F0
{
    char pad0[8];
    Data_140D5D3F0* pData;                        // 0x08
    Source_140D5D3F0* pSource;                    // 0x10
};

// A reference to an entry.
struct EntryRef_140D5D3F0
{
    Entry_140D5D3F0* pEntry;

    bool IsEmpty() const { return pEntry->pData ? pEntry->pData->nCount == 0 : true; }
    Source_140D5D3F0* GetSource() const { return pEntry->pSource; }
};

struct Owner_140D593E0;
struct EntryRef_140D593E0;
bool sub_0000000140D593E0(Owner_140D593E0* pOwner, EntryRef_140D593E0* pRef, int nMode);   // 0x0000000140D593E0

// Sets three values of the entry's source, marks them as set and changed, then has the owner apply them.
// 0x0000000140D5D3F0
bool sub_0000000140D5D3F0(Owner_140D593E0* pOwner, EntryRef_140D5D3F0* pRef, float fX, float fY, float fZ)
{
    if (!pRef->pEntry || pRef->IsEmpty())
        return false;
    Source_140D5D3F0* pSource = pRef->GetSource();
    if (!pSource)
        return false;
    // non-original: the store is written as an intrinsic, which keeps it in front of the two flag words
    pSource->fX = fX;
    pSource->fZ = fZ;
    _mm_store_ss(&pSource->fY, _mm_set_ss(fY));
    pSource->nSet |= 0x2000;
    pSource->nChanged |= 0x2000;
    return sub_0000000140D593E0(pOwner, (EntryRef_140D593E0*)pRef, 0);
}
