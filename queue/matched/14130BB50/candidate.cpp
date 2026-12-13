struct sub_000000014130BB50_Interface
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
};

void sub_00000001413108F0(void* pThis, void (sub_000000014130BB50_Interface::*pMethod)());   // 0x00000001413108F0

// 0x000000014130BB50
void sub_000000014130BB50(void* pThis)
{
    sub_00000001413108F0(pThis, &sub_000000014130BB50_Interface::Slot2);
}
