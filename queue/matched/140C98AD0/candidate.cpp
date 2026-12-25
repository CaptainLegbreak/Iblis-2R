// iblis: std:c++17
#include <new>
#include <string.h>

struct Entry_140C98E30
{
    unsigned long long n00;   // 0x00
    unsigned long long n08;   // 0x08
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140C98E30
{
    Entry_140C98E30* pFirst;                        // 0x00
    Entry_140C98E30* pAssign;                       // 0x08
    Entry_140C98E30* pLast;                         // 0x10
};

static __forceinline Entry_140C98E30* CopyRange(const Entry_140C98E30* p, const Entry_140C98E30* pEnd, Entry_140C98E30* pTo)
{
    for (; p != pEnd; ++pTo, ++p)
        new (pTo) Entry_140C98E30(*p);
    return pTo;
}
struct Vector_140C98E30
{
    Entry_140C98E30* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Gap_140C98E30 InsertGap(Entry_140C98E30* pPosition, unsigned long long n);   // 0x0000000140C98E30
    Entry_140C98E30* InsertRange(Entry_140C98E30* pPosition, const Entry_140C98E30* pFirst, const Entry_140C98E30* pLast);
};

// Inserts copies of a run of elements at a position and returns where the first one went.
// 0x0000000140C98AD0
Entry_140C98E30* Vector_140C98E30::InsertRange(Entry_140C98E30* pPosition, const Entry_140C98E30* pFirst, const Entry_140C98E30* pLast)
{
    const long long nIndex = pPosition - pData;
    const Gap_140C98E30 tGap = InsertGap(pPosition, pLast - pFirst);
    Entry_140C98E30* const pAssign = tGap.pAssign;
    const unsigned long long nAssign = pAssign - tGap.pFirst;
    if (nAssign != 0)
    {
        memcpy(tGap.pFirst, pFirst, (pFirst + nAssign - pFirst) * sizeof(Entry_140C98E30));
        pFirst += nAssign;
    }
    CopyRange(pFirst, pLast, pAssign);
    return pData + nIndex;
}
