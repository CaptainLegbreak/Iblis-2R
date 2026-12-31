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

struct Entry_1408A9A10
{
    void* p;                                // 0x00

    Entry_1408A9A10() {}
    Entry_1408A9A10(const Entry_1408A9A10& tOther) : p(tOther.p) {}
};
static __forceinline Entry_1408A9A10* CopyRange(const Entry_1408A9A10* pFirst, const Entry_1408A9A10* pLast, Entry_1408A9A10* pTo)
{
    for (; pFirst != pLast; ++pTo, ++pFirst)
        new (pTo) Entry_1408A9A10(*pFirst);
    return pTo;
}
// A list with room for 4 entries in place, on the heap for more.
struct List_1408A9A10
{
    Entry_1408A9A10* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: the storage is not the list's own
    Entry_1408A9A10 aBuffer[4];              // 0x18

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        return !nBytes ? nullptr : reinterpret_cast<IMemory_1408A9550*>((IMemory_1408A9550**)&g_0000000141C1DCD0)->Allocate(nBytes, nAlignment);
    }
    __forceinline void Assign(const Entry_1408A9A10* pFirst, const Entry_1408A9A10* pLast)
    {
        const unsigned long long nCount = pLast - pFirst;
        if (nCount)
        {
            if (nCount > (nCapacity & 0x7FFFFFFFFFFFFFFFull))
            {
                pData = static_cast<Entry_1408A9A10*>(Allocate(nCount * sizeof(Entry_1408A9A10), 8));
                nCapacity = nCount & 0x7FFFFFFFFFFFFFFFull;
            }
            CopyRange(pFirst, pLast, pData);
            nSize = nCount;
        }
    }
    __forceinline List_1408A9A10(const List_1408A9A10& tOther)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x8000000000000004ull;
        Assign(tOther.pData, tOther.pData + tOther.nSize);
    }
};
struct Block_1408A9A10
{
    float a[4];
};
struct Point_1408A9A10
{
    float x, y;
};
struct Item_1408A9420
{
    unsigned long long n00;                 // 0x00
    int n08;                                // 0x08
    bool b0C;                               // 0x0C
    unsigned long long n10;                 // 0x10
    int n18;                                // 0x18
    __declspec(align(8)) Block_1408A9A10 t20;   // 0x20
    List_1408A9A10 tList;                   // 0x30
    Block_1408A9A10 t68;                    // 0x68
    Point_1408A9A10 t78;                    // 0x78
};

// Copy-constructs [pFirst, pLast) into raw storage; returns the end of the copies.
// Debug twin: 0x0000000142F6D110
// 0x00000001408A9A10
Item_1408A9420* sub_00000001408A9A10(const Item_1408A9420* pFirst, const Item_1408A9420* pLast, Item_1408A9420* pTo)
{
    for (; pFirst != pLast; ++pFirst, ++pTo)
        new (pTo) Item_1408A9420(*pFirst);
    return pTo;
}
