class sub_0000000141293CA0_Iface
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(int nValue);
};

// 0x0000000141293CA0
void sub_0000000141293CA0(char* pThis)
{
    ((sub_0000000141293CA0_Iface*)(pThis + 0x10))->Slot2(0);
}
