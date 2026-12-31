// iblis: std:c++17
#include <new>
struct IMemory_1408A9550
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Block_14085AB20
{
    float a[4];
};
struct Entry_14085AB20
{
    Block_14085AB20 t;                      // 0x00

    Entry_14085AB20() {}
    Entry_14085AB20(const Entry_14085AB20& tOther) : t(tOther.t) {}
};
static __forceinline Entry_14085AB20* CopyRange(const Entry_14085AB20* pFirst, const Entry_14085AB20* pLast, Entry_14085AB20* pTo)
{
    for (; pFirst != pLast; ++pTo, ++pFirst)
        *pTo = *pFirst;
    return pTo;
}
// A list with room for 8 entries in place, on the heap for more.
struct ItemVector_14085AB20
{
    Entry_14085AB20* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: the storage is not the list's own
    Entry_14085AB20 aBuffer[8];              // 0x18

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        return !nBytes ? nullptr : reinterpret_cast<IMemory_1408A9550*>((IMemory_1408A9550**)&g_0000000141C1DCD0)->Allocate(nBytes, nAlignment);
    }
    __forceinline void Assign(const Entry_14085AB20* pFirst, const Entry_14085AB20* pLast)
    {
        const unsigned long long nCount = pLast - pFirst;
        if (nCount)
        {
            if (nCount > (nCapacity & 0x7FFFFFFFFFFFFFFFull))
            {
                pData = static_cast<Entry_14085AB20*>(Allocate(nCount * sizeof(Entry_14085AB20), 4));
                nCapacity = nCount & 0x7FFFFFFFFFFFFFFFull;
            }
            CopyRange(pFirst, pLast, pData);
            nSize = nCount;
        }
    }
    __forceinline ItemVector_14085AB20(const ItemVector_14085AB20& tOther)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x8000000000000008ull;
        Assign(tOther.pData, tOther.pData + tOther.nSize);
    }
};


// Copy-constructs [pFirst, pLast) into raw storage; returns the end of the copies.
// 0x000000014085AB20
ItemVector_14085AB20* sub_000000014085AB20(const ItemVector_14085AB20* pFirst, const ItemVector_14085AB20* pLast, ItemVector_14085AB20* pTo)
{
    for (; pFirst != pLast; ++pFirst, ++pTo)
        new (pTo) ItemVector_14085AB20(*pFirst);
    return pTo;
}
