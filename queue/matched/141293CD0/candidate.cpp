class sub_0000000141293CD0_Iface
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

// 0x0000000141293CD0
void sub_0000000141293CD0(char* pThis)
{
    ((sub_0000000141293CD0_Iface*)(pThis + 0x10))->Slot6(0);
}
