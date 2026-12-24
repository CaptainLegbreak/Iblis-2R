struct sub_00000001409B7390_Resource
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Release();
};

struct sub_00000001409B7390_Item
{
    char pad0x00[0x08];
    sub_00000001409B7390_Resource* pResource;   // 0x08
};

struct sub_00000001409B7390_Pool
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Free(sub_00000001409B7390_Item* pItem);
};

struct sub_00000001409B7390_Owner
{
    char pad0x00[0x10];
    sub_00000001409B7390_Pool* pPool;           // 0x10
};

// 0x00000001409B7390
void sub_00000001409B7390(sub_00000001409B7390_Owner* pThis, sub_00000001409B7390_Item* pItem)
{
    if (pItem == nullptr)
    {
        return;
    }
    if (pItem->pResource != nullptr)
    {
        pItem->pResource->Release();
        pItem->pResource = nullptr;
    }
    pThis->pPool->Free(pItem);
}
