class sub_000000014131A220_Iface
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6(int nValue);
};

// 0x000000014131A220
void sub_000000014131A220(char* pThis)
{
    ((sub_000000014131A220_Iface*)(pThis + 0x10))->Slot6(0);
}
