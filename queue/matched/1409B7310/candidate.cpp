struct Manager_1409B7310
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void* pItem);
};

struct Owner_1409B7310
{
    char _pad00[0x10];
    Manager_1409B7310* pManager;    // 0x10
};

struct Object_1409BB1D0;
void sub_00000001409BB1D0(Object_1409BB1D0* pThis);   // 0x00000001409BB1D0

// 0x00000001409B7310
void sub_00000001409B7310(Owner_1409B7310* pOwner, void* pItem)
{
    if (pItem)
    {
        Manager_1409B7310* pManager = pOwner->pManager;
        sub_00000001409BB1D0((Object_1409BB1D0*)pItem);
        pManager->Slot4(pItem);
    }
}
