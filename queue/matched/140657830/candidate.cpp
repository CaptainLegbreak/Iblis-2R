class sub_0000000140657830_Iface
{
public:
    virtual void Slot0();
    virtual void Slot1();
};

// 0x0000000140657830
void sub_0000000140657830(char* pThis)
{
    ((sub_0000000140657830_Iface*)(pThis + 0xB0))->Slot1();
}
