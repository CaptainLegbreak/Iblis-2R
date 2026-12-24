struct Item_1409AB3B0
{
    virtual ~Item_1409AB3B0();
};

struct Pool_1409AB3B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Owner_1409AB3B0
{
    char _pad00[0x10];
    Pool_1409AB3B0* pPool;          // 0x10
};

// 0x00000001409AB3B0
void sub_00000001409AB3B0(Owner_1409AB3B0* pOwner, Item_1409AB3B0* pItem)
{
    if (pItem)
    {
        pOwner->pPool->Free((pItem->~Item_1409AB3B0(), pItem));
    }
}
