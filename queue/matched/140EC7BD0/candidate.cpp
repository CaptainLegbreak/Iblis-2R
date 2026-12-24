class sub_0000000140EC7BD0_Iface
{
public:
    virtual void Slot0();
    virtual void Slot1();
};

// 0x0000000140EC7BD0
void sub_0000000140EC7BD0(char* pThis)
{
    ((sub_0000000140EC7BD0_Iface*)(pThis + 0x1C8))->Slot1();
}
