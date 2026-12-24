// 0x0000000140907340  moves a range of {int, int, callback} entries into uninitialized storage, returns the end of the destination
#include <new>

unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

// A type-erased callback: 0x28 bytes of storage, moved by 0x14007FF80.
struct Callback_140907340
{
    unsigned long long aWords[5];

    Callback_140907340(Callback_140907340&& tSource)
    {
        aWords[0] = 1;
        sub_000000014007FF80(aWords, tSource.aWords);
    }
};

struct Value_140907340
{
    int nB;                                          // +0x00
    Callback_140907340 tCallback;                    // +0x08
};

struct Entry_140907340
{
    int nA;                                          // +0x00
    Value_140907340 tValue;                          // +0x08
};

// 0x0000000140907340
Entry_140907340* sub_0000000140907340(Entry_140907340* pFirst, Entry_140907340* pLast, Entry_140907340* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        ::new (static_cast<void*>(pDest)) Entry_140907340(static_cast<Entry_140907340&&>(*pFirst));
    return pDest;
}
