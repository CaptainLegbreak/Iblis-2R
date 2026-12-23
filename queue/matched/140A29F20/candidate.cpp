struct Manager_140A29F20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void* pItem);
};

struct Owner_140A29F20
{
    char _pad00[0x10];
    Manager_140A29F20* pManager;    // 0x10
};

struct Object_140A2DDE0;
void sub_0000000140A2DDE0(Object_140A2DDE0* pThis);   // 0x0000000140A2DDE0

// 0x0000000140A29F20
void sub_0000000140A29F20(Owner_140A29F20* pOwner, void* pItem)
{
    if (pItem)
    {
        Manager_140A29F20* pManager = pOwner->pManager;
        sub_0000000140A2DDE0((Object_140A2DDE0*)pItem);
        pManager->Slot4(pItem);
    }
}
