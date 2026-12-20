#include <new>
struct GlobalAllocator_1408CC020
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Item_1408CC020
{
    int a[4];
};

// A vector of 16-byte items with room for 8 of its own (bNotOwned set while it uses that buffer).
struct ItemVector_1408CC020
{
    Item_1408CC020* pData;                      // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    Item_1408CC020 aBuffer[8];                  // 0x18

    ItemVector_1408CC020(const ItemVector_1408CC020& other)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 8;
        bNotOwned = 1;
        const Item_1408CC020* pFirst = other.pData;
        const Item_1408CC020* pLast = pFirst + other.nSize;
        unsigned long long nCount = pLast - pFirst;
        if (nCount)
        {
            if (nCount > 8)
            {
                unsigned long long nBytes = nCount * sizeof(Item_1408CC020);
                Item_1408CC020* pNew = nBytes ? (Item_1408CC020*)reinterpret_cast<GlobalAllocator_1408CC020*>(&g_0000000141D0CEA0)->Allocate(nBytes, 4) : 0;
                pData = pNew;
                nCapacity = nCount;
                bNotOwned = 0;
            }
            Item_1408CC020* pDest = pData;
            for (; pFirst != pLast; ++pFirst, ++pDest)
                *pDest = *pFirst;
            nSize = nCount;
        }
    }
};

// Copy-constructs [pFirst, pLast) into the uninitialised storage at pDest; returns the end of the copies.
// 0x00000001408CC020
ItemVector_1408CC020* sub_00000001408CC020(const ItemVector_1408CC020* pFirst, const ItemVector_1408CC020* pLast, ItemVector_1408CC020* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) ItemVector_1408CC020(*pFirst);
    return pDest;
}
