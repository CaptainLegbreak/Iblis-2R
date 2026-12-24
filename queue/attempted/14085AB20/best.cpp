#include <new>
struct GlobalAllocator_14085AB20
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Item_14085AB20
{
    int a[4];
};

// A vector of 16-byte items with room for 8 of its own (bNotOwned set while it uses that buffer).
struct ItemVector_14085AB20
{
    Item_14085AB20* pData;                      // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    Item_14085AB20 aBuffer[8];                  // 0x18

    ItemVector_14085AB20(const ItemVector_14085AB20& other)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 8;
        bNotOwned = 1;
        const Item_14085AB20* pFirst = other.pData;
        const Item_14085AB20* pLast = pFirst + other.nSize;
        unsigned long long nCount = pLast - pFirst;
        if (nCount)
        {
            if (nCount > 8)
            {
                unsigned long long nBytes = nCount * sizeof(Item_14085AB20);
                Item_14085AB20* pNew = nBytes ? (Item_14085AB20*)reinterpret_cast<GlobalAllocator_14085AB20*>(&g_0000000141C1DCD0)->Allocate(nBytes, 4) : 0;
                pData = pNew;
                nCapacity = nCount;
                bNotOwned = 0;
            }
            Item_14085AB20* pDest = pData;
            for (; pFirst != pLast; ++pFirst, ++pDest)
                *pDest = *pFirst;
            nSize = nCount;
        }
    }
};

// Copy-constructs [pFirst, pLast) into the uninitialised storage at pDest; returns the end of the copies.
// 0x000000014085AB20
ItemVector_14085AB20* sub_000000014085AB20(const ItemVector_14085AB20* pFirst, const ItemVector_14085AB20* pLast, ItemVector_14085AB20* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) ItemVector_14085AB20(*pFirst);
    return pDest;
}
