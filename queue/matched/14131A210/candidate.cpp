class sub_000000014131A210_Iface
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7(int nValue);
};

// 0x000000014131A210
void sub_000000014131A210(char* pThis)
{
    ((sub_000000014131A210_Iface*)(pThis + 0x10))->Slot7(0);
}
