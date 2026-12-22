// 0x0000000140979D80  moves a range of {int, int, callback} entries into uninitialized storage, returns the end of the destination
#include <new>

unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

// A type-erased callback: 0x28 bytes of storage, moved by 0x14008F8C0.
struct Callback_140979D80
{
    unsigned long long aWords[5];

    Callback_140979D80(Callback_140979D80&& tSource)
    {
        aWords[0] = 1;
        sub_000000014008F8C0(aWords, tSource.aWords);
    }
};

struct Value_140979D80
{
    int nB;                                          // +0x00
    Callback_140979D80 tCallback;                    // +0x08
};

struct Entry_140979D80
{
    int nA;                                          // +0x00
    Value_140979D80 tValue;                          // +0x08
};

// 0x0000000140979D80
Entry_140979D80* sub_0000000140979D80(Entry_140979D80* pFirst, Entry_140979D80* pLast, Entry_140979D80* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        ::new (static_cast<void*>(pDest)) Entry_140979D80(static_cast<Entry_140979D80&&>(*pFirst));
    return pDest;
}
