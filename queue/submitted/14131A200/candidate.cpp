class sub_000000014131A200_Iface
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11(int nValue);
};

// 0x000000014131A200
void sub_000000014131A200(char* pThis)
{
    ((sub_000000014131A200_Iface*)(pThis + 0x10))->Slot11(0);
}
