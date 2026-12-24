struct sub_00000001409B74C0_Resource
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Release();
};

struct sub_00000001409B74C0_Item
{
    char pad0x00[0x10];
    sub_00000001409B74C0_Resource* pResource;   // 0x10
};

struct sub_00000001409B74C0_Pool
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Free(sub_00000001409B74C0_Item* pItem);
};

struct sub_00000001409B74C0_Owner
{
    char pad0x00[0x10];
    sub_00000001409B74C0_Pool* pPool;           // 0x10
};

// 0x00000001409B74C0
void sub_00000001409B74C0(sub_00000001409B74C0_Owner* pThis, sub_00000001409B74C0_Item* pItem)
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
