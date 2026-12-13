class sub_00000001414E0CB0_Iface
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
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(int nValue);
};

// 0x00000001414E0CB0
void sub_00000001414E0CB0(char* pThis)
{
    ((sub_00000001414E0CB0_Iface*)(pThis + 0x10))->Slot13(0);
}
