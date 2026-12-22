extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Result_140853230;
struct ISource_140853230;
template <class T> struct TaggedSlot_140853230;
Result_140853230* sub_0000000140853230(Result_140853230* pResult, TaggedSlot_140853230<ISource_140853230>* pSource);   // 0x0000000140853230

// A counted object whose count is its first word.
struct Counted_140851DD0
{
    long volatile nRefs;                    // 0x00
};

// A 0x110-byte entry: a counted reference, then a callable copied by 0x140853230.
struct Entry_140851DD0
{
    Counted_140851DD0* pObject;             // 0x00
    char tCallable[0x108];                  // 0x08

    __forceinline Entry_140851DD0(const Entry_140851DD0& tOther) : pObject(tOther.pObject)
    {
        if (pObject)
            _InterlockedExchangeAdd(&pObject->nRefs, 1);
        sub_0000000140853230((Result_140853230*)tCallable, (TaggedSlot_140853230<ISource_140853230>*)tOther.tCallable);
    }
};

// The global array of entries: data, count, and the capacity with the inline-storage flag in its top bit.
extern Entry_140851DD0* g_0000000141E4BE98;          // 0x0000000141E4BE98
extern unsigned long long g_0000000141E4BEA0;        // 0x0000000141E4BEA0
extern unsigned long long g_0000000141E4BEA8;        // 0x0000000141E4BEA8

void sub_0000000140851E90(unsigned long long nUnused, unsigned long long nMinimum);   // 0x0000000140851E90
// iblis: differs the first argument is the array itself, folded away by link-time code generation; the count already in rcx stands in for it

inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

// Appends a copy of tValue to the global array, growing it first when full; a value that lives in the array
// itself is re-read from the new storage.
// 0x0000000140851DD0
void sub_0000000140851DD0(void* pUnused, const Entry_140851DD0& tValue)
{
    long long nIndex = &tValue - g_0000000141E4BE98;
    if (g_0000000141E4BEA0 == (g_0000000141E4BEA8 & 0x7FFFFFFFFFFFFFFF))
        sub_0000000140851E90(g_0000000141E4BEA0, g_0000000141E4BEA0 + 1);
    Entry_140851DD0* pEnd = g_0000000141E4BE98 + g_0000000141E4BEA0;
    const Entry_140851DD0* pSource = &tValue;
    if ((unsigned long long)nIndex < g_0000000141E4BEA0)
        pSource = g_0000000141E4BE98 + nIndex;
    new (pEnd) Entry_140851DD0(*pSource);
    ++g_0000000141E4BEA0;
}
