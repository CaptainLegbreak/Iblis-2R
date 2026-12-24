struct sub_0000000141286770_Interface
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
};

void sub_000000014128A300(void* pThis, void (sub_0000000141286770_Interface::*pMethod)());   // 0x000000014128A300

// 0x0000000141286770
void sub_0000000141286770(void* pThis)
{
    sub_000000014128A300(pThis, &sub_0000000141286770_Interface::Slot4);
}
