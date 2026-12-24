extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Result_1407E2080;
struct ISource_1407E2080;
template <class T> struct TaggedSlot_1407E2080;
Result_1407E2080* sub_00000001407E2080(Result_1407E2080* pResult, TaggedSlot_1407E2080<ISource_1407E2080>* pSource);   // 0x00000001407E2080

// A counted object whose count is its first word.
struct Counted_1407E0C20
{
    long volatile nRefs;                    // 0x00
};

// A 0x110-byte entry: a counted reference, then a callable copied by 0x1407E2080.
struct Entry_1407E0C20
{
    Counted_1407E0C20* pObject;             // 0x00
    char tCallable[0x108];                  // 0x08

    __forceinline Entry_1407E0C20(const Entry_1407E0C20& tOther) : pObject(tOther.pObject)
    {
        if (pObject)
            _InterlockedExchangeAdd(&pObject->nRefs, 1);
        sub_00000001407E2080((Result_1407E2080*)tCallable, (TaggedSlot_1407E2080<ISource_1407E2080>*)tOther.tCallable);
    }
};

// The global array of entries: data, count, and the capacity with the inline-storage flag in its top bit.
extern Entry_1407E0C20* g_0000000141D5CBE8;          // 0x0000000141D5CBE8
extern unsigned long long g_0000000141D5CBF0;        // 0x0000000141D5CBF0
extern unsigned long long g_0000000141D5CBF8;        // 0x0000000141D5CBF8

void sub_00000001407E0CE0(unsigned long long nUnused, unsigned long long nMinimum);   // 0x00000001407E0CE0
// iblis: differs the first argument is the array itself, folded away by link-time code generation; the count already in rcx stands in for it

inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

// Appends a copy of tValue to the global array, growing it first when full; a value that lives in the array
// itself is re-read from the new storage.
// 0x00000001407E0C20
void sub_00000001407E0C20(void* pUnused, const Entry_1407E0C20& tValue)
{
    long long nIndex = &tValue - g_0000000141D5CBE8;
    if (g_0000000141D5CBF0 == (g_0000000141D5CBF8 & 0x7FFFFFFFFFFFFFFF))
        sub_00000001407E0CE0(g_0000000141D5CBF0, g_0000000141D5CBF0 + 1);
    Entry_1407E0C20* pEnd = g_0000000141D5CBE8 + g_0000000141D5CBF0;
    const Entry_1407E0C20* pSource = &tValue;
    if ((unsigned long long)nIndex < g_0000000141D5CBF0)
        pSource = g_0000000141D5CBE8 + nIndex;
    new (pEnd) Entry_1407E0C20(*pSource);
    ++g_0000000141D5CBF0;
}
