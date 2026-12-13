struct sub_0000000141332DD0_Interface
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};

void sub_00000001413108F0(void* pThis, void (sub_0000000141332DD0_Interface::*pMethod)());   // 0x00000001413108F0

// 0x0000000141332DD0
void sub_0000000141332DD0(void* pThis)
{
    sub_00000001413108F0(pThis, &sub_0000000141332DD0_Interface::Slot3);
}
