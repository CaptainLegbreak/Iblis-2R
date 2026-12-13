struct sub_0000000141379170_Interface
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
    virtual void Slot10();
};

void sub_00000001413108F0(void* pThis, void (sub_0000000141379170_Interface::*pMethod)());   // 0x00000001413108F0

// 0x0000000141379170
void sub_0000000141379170(void* pThis)
{
    sub_00000001413108F0(pThis, &sub_0000000141379170_Interface::Slot10);
}
