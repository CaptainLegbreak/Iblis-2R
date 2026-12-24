class sub_0000000141293C80_Iface
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3(int nValue);
};

// 0x0000000141293C80
void sub_0000000141293C80(char* pThis)
{
    ((sub_0000000141293C80_Iface*)(pThis + 0x10))->Slot3(0);
}
