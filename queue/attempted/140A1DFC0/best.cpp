struct Item_140A1DFC0
{
    virtual ~Item_140A1DFC0();
};

struct Pool_140A1DFC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Owner_140A1DFC0
{
    char _pad00[0x10];
    Pool_140A1DFC0* pPool;          // 0x10
};

// 0x0000000140A1DFC0
void sub_0000000140A1DFC0(Owner_140A1DFC0* pOwner, Item_140A1DFC0* pItem)
{
    if (pItem)
    {
        Pool_140A1DFC0* pPool = pOwner->pPool;
        pItem->~Item_140A1DFC0();
        pPool->Free(pItem);
    }
}
