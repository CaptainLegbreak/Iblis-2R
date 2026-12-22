struct Allocator_141D0CEA0
{
    struct Table
    {
        void* pSlot0;
        void* (*Allocate)(Allocator_141D0CEA0* pThis, unsigned long long nSize, unsigned long long nAlign);
    }* pTable;
};
extern Allocator_141D0CEA0 g_0000000141D0CEA0;   // 0x0000000141D0CEA0
#include <new>

struct Rest_1409B1BA0
{
    char aData[0x128];
    Rest_1409B1BA0(const Rest_1409B1BA0& t);   // 0x000000014097B540
};

struct Item_1409B1BA0
{
    void* p00;                              // 0x00
    Rest_1409B1BA0 tRest;                   // 0x08
};

inline Item_1409B1BA0* CopyItems(Item_1409B1BA0* pFirst, Item_1409B1BA0* pLast, Item_1409B1BA0* pTo)
{
    for (; pFirst != pLast; ++pFirst, ++pTo)
        new (pTo) Item_1409B1BA0(*pFirst);
    return pTo;
}

// An array whose capacity's top bit marks storage it doesn't own.
struct Array_1409B1BA0
{
    Item_1409B1BA0* pData;                  // 0x00
    long long nSize;                        // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct List_1409B1BA0
{
    Item_1409B1BA0* pData;                  // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    List_1409B1BA0(List_1409B1BA0&& t) : pData(nullptr), nSize(0), nCapacity(0)
    {
        Item_1409B1BA0* pFirst = t.pData;
        if (t.nCapacity >= 0)
        {
            pData = pFirst;
            nSize = t.nSize;
            nCapacity = t.nCapacity & 0x7FFFFFFFFFFFFFFF;
            t.nCapacity &= 0x8000000000000000;
            t.pData = nullptr;
            t.nSize = 0;
        }
        else
            Assign(pFirst, pFirst + t.nSize);
    }
    void Assign(Item_1409B1BA0* pFirst, Item_1409B1BA0* pLast)
    {
        
        long long nCount = pLast - pFirst;
        Item_1409B1BA0* pNew = nullptr;
        if (nCount * sizeof(Item_1409B1BA0))
            pNew = (Item_1409B1BA0*)g_0000000141D0CEA0.pTable->Allocate(&g_0000000141D0CEA0, nCount * sizeof(Item_1409B1BA0), 8);
        pData = pNew;
        nCapacity = nCount & 0x7FFFFFFFFFFFFFFF;
        CopyItems(pFirst, pLast, pNew);
        nSize = nCount;
    }
};

struct Set_1409B1BA0
{
    List_1409B1BA0 tItems;                  // 0x00
    bool b18;                               // 0x18
    int n20;                                // 0x20

    Set_1409B1BA0(Set_1409B1BA0&& t);
};

// Takes the items over when the other set owns them, copies them otherwise.
// 0x00000001409B1BA0
Set_1409B1BA0::Set_1409B1BA0(Set_1409B1BA0&& t) : tItems((List_1409B1BA0&&)t.tItems), b18(t.b18), n20(t.n20)
{
}
