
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
struct Data_140D5C360
{
    char pad0[8];
    Atomic<long> nCount;                    // 0x08
};

struct Source_140D5C360
{
    char pad00[0x30];
    int nFirst;                             // 0x30
    int nSecond;                            // 0x34
    int nThird;                             // 0x38
    int nFourth;                            // 0x3C
    char pad40[0xA4 - 0x40];
    unsigned int nSet;                      // 0xA4
    unsigned int nChanged;                  // 0xA8
};

struct Entry_140D5C360
{
    char pad0[8];
    Data_140D5C360* pData;                        // 0x08
    Source_140D5C360* pSource;                    // 0x10
};

// A reference to an entry.
struct EntryRef_140D5C360
{
    Entry_140D5C360* pEntry;

    bool IsEmpty() const { return pEntry->pData ? pEntry->pData->nCount == 0 : true; }
    Source_140D5C360* GetSource() const { return pEntry->pSource; }
};

struct Owner_140D593E0;
struct EntryRef_140D593E0;
bool sub_0000000140D593E0(Owner_140D593E0* pOwner, EntryRef_140D593E0* pRef, int nMode);   // 0x0000000140D593E0
int sub_0000000140D59830(void* pUnused, int nTimeUnit);   // 0x0000000140D59830

// Sets four values of the entry's source (two of them converted from time units), then has the owner apply them.
// 0x0000000140D5C360
bool sub_0000000140D5C360(Owner_140D593E0* pOwner, EntryRef_140D5C360* pRef, int nFirst, int nSecond, int nThird, int nFourth)
{
    if (!pRef->pEntry || pRef->IsEmpty())
        return false;
    Source_140D5C360* pSource = pRef->GetSource();
    if (!pSource)
        return false;
    // non-original: a lambda around the code; the original probably inlined a helper here
    return [&]() -> bool
    {
    pSource->nFirst = nFirst;
    pSource->nSecond = nSecond;
    pSource->nThird = sub_0000000140D59830(pOwner, nThird);
    pSource->nFourth = sub_0000000140D59830(pOwner, nFourth);
    pSource->nSet |= 0x40;
    pSource->nChanged |= 0x40;
    return sub_0000000140D593E0(pOwner, (EntryRef_140D593E0*)pRef, 0);
    }();
}
