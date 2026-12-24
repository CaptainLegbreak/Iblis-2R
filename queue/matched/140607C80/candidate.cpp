class sub_0000000140607C80_Iface
{
public:
    virtual void Slot0();
    virtual void Slot1();
};

// 0x0000000140607C80
void sub_0000000140607C80(char* pThis)
{
    ((sub_0000000140607C80_Iface*)(pThis + 0x570))->Slot1();
}
