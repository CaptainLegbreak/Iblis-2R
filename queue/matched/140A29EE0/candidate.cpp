struct Manager_140A29EE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void* pItem);
};

struct Owner_140A29EE0
{
    char _pad00[0x10];
    Manager_140A29EE0* pManager;    // 0x10
};

struct Object_140A312B0;
void sub_0000000140A312B0(Object_140A312B0* pThis);   // 0x0000000140A312B0

// 0x0000000140A29EE0
void sub_0000000140A29EE0(Owner_140A29EE0* pOwner, void* pItem)
{
    if (pItem)
    {
        Manager_140A29EE0* pManager = pOwner->pManager;
        sub_0000000140A312B0((Object_140A312B0*)pItem);
        pManager->Slot4(pItem);
    }
}
