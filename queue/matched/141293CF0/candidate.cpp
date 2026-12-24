class sub_0000000141293CF0_Iface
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
    virtual void Slot10(int nValue);
};

// 0x0000000141293CF0
void sub_0000000141293CF0(char* pThis)
{
    ((sub_0000000141293CF0_Iface*)(pThis + 0x10))->Slot10(0);
}
