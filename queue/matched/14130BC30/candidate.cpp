struct sub_000000014130BC30_Interface
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
};

void sub_00000001413108F0(void* pThis, void (sub_000000014130BC30_Interface::*pMethod)());   // 0x00000001413108F0

// 0x000000014130BC30
void sub_000000014130BC30(void* pThis)
{
    sub_00000001413108F0(pThis, &sub_000000014130BC30_Interface::Slot4);
}
