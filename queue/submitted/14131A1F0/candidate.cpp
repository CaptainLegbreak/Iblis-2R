class sub_000000014131A1F0_Iface
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(int nValue);
};

// 0x000000014131A1F0
void sub_000000014131A1F0(char* pThis)
{
    ((sub_000000014131A1F0_Iface*)(pThis + 0x10))->Slot2(0);
}
