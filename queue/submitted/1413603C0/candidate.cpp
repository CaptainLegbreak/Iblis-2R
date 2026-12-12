struct sub_00000001413603C0_Interface
{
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
};

void sub_00000001413108F0(void* pThis, void (sub_00000001413603C0_Interface::*pMethod)());   // 0x00000001413108F0

// 0x00000001413603C0
void sub_00000001413603C0(void* pThis)
{
    sub_00000001413108F0(pThis, &sub_00000001413603C0_Interface::Slot9);
}
