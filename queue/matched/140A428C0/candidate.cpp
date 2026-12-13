// Releases an item: drops its attached object, resets it, and hands it back to the owner's pool.
struct Attached_0000000140A428C0
{
    virtual void Slot0(); virtual void Slot1();
    virtual void Release();
};

struct Item_0000000140A428C0
{
    void* pUnk0x00;
    Attached_0000000140A428C0* pAttached;   // 0x08
};

struct Pool_0000000140A428C0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Return(Item_0000000140A428C0* pItem);
};

struct Owner_0000000140A428C0
{
    char unk0x00[0x10];
    Pool_0000000140A428C0* pPool;   // 0x10
};

void sub_0000000140A3D6F0(Item_0000000140A428C0* pItem);   // 0x0000000140A3D6F0

// 0x0000000140A428C0
void sub_0000000140A428C0(Owner_0000000140A428C0* pThis, Item_0000000140A428C0* pItem)
{
    if (!pItem)
    {
        return;
    }
    if (pItem->pAttached)
    {
        pItem->pAttached->Release();
        pItem->pAttached = 0;
    }
    Pool_0000000140A428C0* pPool = pThis->pPool;
    sub_0000000140A3D6F0(pItem);
    pPool->Return(pItem);
}
