class sub_0000000141293C90_Iface
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(int nValue);
};

// 0x0000000141293C90
void sub_0000000141293C90(char* pThis)
{
    ((sub_0000000141293C90_Iface*)(pThis + 0x10))->Slot5(0);
}
