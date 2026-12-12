struct sub_000000014136C910_Interface
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
};

void sub_00000001413108F0(void* pThis, void (sub_000000014136C910_Interface::*pMethod)());   // 0x00000001413108F0

// 0x000000014136C910
void sub_000000014136C910(void* pThis)
{
    sub_00000001413108F0(pThis, &sub_000000014136C910_Interface::Slot5);
}
