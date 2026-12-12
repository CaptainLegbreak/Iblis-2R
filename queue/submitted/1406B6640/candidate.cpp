struct View_1406B6640
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9(bool bValue);
    virtual void Slot10(bool bValue);
};

struct Owner_1406B6640
{
    char _pad000[0x580];
    View_1406B6640* pView;          // 0x580
    char _pad588[0x5B4 - 0x588];
    bool bShown;                    // 0x5B4
};

// 0x00000001406B6640
void sub_00000001406B6640(Owner_1406B6640* pOwner)
{
    pOwner->bShown = true;
    pOwner->pView->Slot10(true);
    pOwner->pView->Slot9(pOwner->bShown);
}
