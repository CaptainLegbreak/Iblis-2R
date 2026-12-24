struct sub_0000000141286630_Interface
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
};

void sub_000000014128A300(void* pThis, void (sub_0000000141286630_Interface::*pMethod)());   // 0x000000014128A300

// 0x0000000141286630
void sub_0000000141286630(void* pThis)
{
    sub_000000014128A300(pThis, &sub_0000000141286630_Interface::Slot2);
}
