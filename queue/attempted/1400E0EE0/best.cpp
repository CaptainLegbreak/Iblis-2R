// Move assignment: copies the 20-character name, takes over or copies the item list (64 items kept inline),
// then copies the remaining fields.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Item_1400E0EE0
{
    long long n00;
    long long n08;
};

// An item list with room for 64 items inside it; the capacity's top bit marks storage it does not own.
struct ItemList_1400E0EE0
{
    Item_1400E0EE0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    Item_1400E0EE0 aInline[64];             // 0x18

    ItemList_1400E0EE0& operator=(ItemList_1400E0EE0&& tOther)
    {
        if (this != &tOther)
        {
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
                pData = nullptr;
            }
            if (!tOther.bNotOwned)
            {
                bNotOwned = 0;
                pData = tOther.pData;
                nSize = tOther.nSize;
                nCapacity = tOther.nCapacity;
                tOther.nCapacity = 0;
                tOther.pData = nullptr;
                tOther.nSize = 0;
            }
            else
            {
                nSize = 0;
                Item_1400E0EE0* pFrom = tOther.pData;
                Item_1400E0EE0* pEnd = pFrom + tOther.nSize;
                unsigned long long nCount = pEnd - pFrom;
                if (nCount > nCapacity || !bNotOwned)
                {
                    pData = (Item_1400E0EE0*)sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Item_1400E0EE0), 0x10);
                    bNotOwned = 0;
                    nCapacity = nCount;
                }
                Item_1400E0EE0* pTo = pData;
                for (; pFrom != pEnd; ++pFrom, ++pTo)
                    *pTo = *pFrom;
                nSize = nCount;
            }
        }
        return *this;
    }
};

struct Record_1400E0EE0
{
    wchar_t aName[20];                      // 0x000
    ItemList_1400E0EE0 tItems;              // 0x028
    unsigned long long n440;                // 0x440
    unsigned long long n448;                // 0x448
    int n450;                               // 0x450
    int n454;                               // 0x454

    Record_1400E0EE0& operator=(Record_1400E0EE0&& tOther);
};

// 0x00000001400E0EE0
Record_1400E0EE0& Record_1400E0EE0::operator=(Record_1400E0EE0&& tOther)
{
    for (unsigned long long i = 0; i < 20; ++i)
        aName[i] = tOther.aName[i];
    tItems = static_cast<ItemList_1400E0EE0&&>(tOther.tItems);
    n440 = tOther.n440;
    n448 = tOther.n448;
    n450 = tOther.n450;
    n454 = tOther.n454;
    return *this;
}
