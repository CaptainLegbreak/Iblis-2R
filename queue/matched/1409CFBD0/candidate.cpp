// Releases an item: drops its attached object, resets it, and hands it back to the owner's pool.
struct Attached_00000001409CFBD0
{
    virtual void Slot0(); virtual void Slot1();
    virtual void Release();
};

struct Object_1409CAA00
{
    void* pUnk0x00;
    Attached_00000001409CFBD0* pAttached;   // 0x08
};

struct Pool_00000001409CFBD0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Return(Object_1409CAA00* pItem);
};

struct Owner_00000001409CFBD0
{
    char unk0x00[0x10];
    Pool_00000001409CFBD0* pPool;   // 0x10
};

void sub_00000001409CAA00(Object_1409CAA00* pObject);   // 0x00000001409CAA00

// 0x00000001409CFBD0
void sub_00000001409CFBD0(Owner_00000001409CFBD0* pThis, Object_1409CAA00* pItem)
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
    Pool_00000001409CFBD0* pPool = pThis->pPool;
    sub_00000001409CAA00(pItem);
    pPool->Return(pItem);
}
