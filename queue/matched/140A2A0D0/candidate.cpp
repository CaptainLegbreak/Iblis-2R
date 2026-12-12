struct sub_0000000140A2A0D0_Resource
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Release();
};

struct sub_0000000140A2A0D0_Item
{
    char pad0x00[0x10];
    sub_0000000140A2A0D0_Resource* pResource;   // 0x10
};

struct sub_0000000140A2A0D0_Pool
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Free(sub_0000000140A2A0D0_Item* pItem);
};

struct sub_0000000140A2A0D0_Owner
{
    char pad0x00[0x10];
    sub_0000000140A2A0D0_Pool* pPool;           // 0x10
};

// 0x0000000140A2A0D0
void sub_0000000140A2A0D0(sub_0000000140A2A0D0_Owner* pThis, sub_0000000140A2A0D0_Item* pItem)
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
