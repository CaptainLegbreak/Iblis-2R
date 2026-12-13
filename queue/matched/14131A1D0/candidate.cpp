class sub_000000014131A1D0_Iface
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3(int nValue);
};

// 0x000000014131A1D0
void sub_000000014131A1D0(char* pThis)
{
    ((sub_000000014131A1D0_Iface*)(pThis + 0x10))->Slot3(0);
}
