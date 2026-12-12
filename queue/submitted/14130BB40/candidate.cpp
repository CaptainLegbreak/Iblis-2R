struct sub_000000014130BB40_Interface
{
    virtual void Slot0();
    virtual void Slot1();
};

void sub_00000001413108F0(void* pThis, void (sub_000000014130BB40_Interface::*pMethod)());   // 0x00000001413108F0

// 0x000000014130BB40
void sub_000000014130BB40(void* pThis)
{
    sub_00000001413108F0(pThis, &sub_000000014130BB40_Interface::Slot1);
}
