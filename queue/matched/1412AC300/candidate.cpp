struct sub_00000001412AC300_Interface
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};

void sub_000000014128A300(void* pThis, void (sub_00000001412AC300_Interface::*pMethod)());   // 0x000000014128A300

// 0x00000001412AC300
void sub_00000001412AC300(void* pThis)
{
    sub_000000014128A300(pThis, &sub_00000001412AC300_Interface::Slot3);
}
