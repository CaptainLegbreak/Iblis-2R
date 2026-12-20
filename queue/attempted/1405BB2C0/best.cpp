// Move constructor of an array with room for 10 two-pointer entries in itself: takes over owned storage and leaves
// the source empty; storage the source does not own (top bit of the capacity word) is moved entry by entry.

#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Pair_1405BB2C0
{
    void* pFirst;       // 0x00
    void* pSecond;      // 0x08

    Pair_1405BB2C0(Pair_1405BB2C0&& tOther) : pFirst(tOther.pFirst), pSecond(tOther.pSecond)
    {
        tOther.pFirst = nullptr;
        tOther.pSecond = nullptr;
    }
};

struct InlineArray_1405BB2C0
{
    enum { N = 10 };

    Pair_1405BB2C0* pData;                      // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[N * sizeof(Pair_1405BB2C0)];   // 0x18

    InlineArray_1405BB2C0(InlineArray_1405BB2C0&& tOther);

    void Assign(Pair_1405BB2C0* pFirst, Pair_1405BB2C0* pLast)
    {
        unsigned long long nCount = pLast - pFirst;
        Pair_1405BB2C0* pTo = pData;
        if (nCount > N)
        {
            pTo = (Pair_1405BB2C0*)sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Pair_1405BB2C0), 16);
            pData = pTo;
            nCapacity = nCount;
            bNotOwned = 0;
        }
        for (; pFirst != pLast; ++pFirst, ++pTo)
        {
            new (pTo) Pair_1405BB2C0(static_cast<Pair_1405BB2C0&&>(*pFirst));
        }
        nSize = nCount;
    }
};

// 0x00000001405BB2C0
InlineArray_1405BB2C0::InlineArray_1405BB2C0(InlineArray_1405BB2C0&& tOther)
    : pData((Pair_1405BB2C0*)aBuffer), nSize(0), nCapacity(10), bNotOwned(1)
{
    Pair_1405BB2C0* pFirst = tOther.pData;
    if (!tOther.bNotOwned)
    {
        bNotOwned = 0;
        pData = pFirst;
        nSize = tOther.nSize;
        nCapacity = tOther.nCapacity;
        tOther.nCapacity = 0;
        tOther.pData = nullptr;
        tOther.nSize = 0;
    }
    else
    {
        Assign(pFirst, pFirst + tOther.nSize);
    }
}
