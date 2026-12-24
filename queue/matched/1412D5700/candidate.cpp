struct sub_00000001412D5700_Interface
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

void sub_000000014128A300(void* pThis, void (sub_00000001412D5700_Interface::*pMethod)());   // 0x000000014128A300

// 0x00000001412D5700
void sub_00000001412D5700(void* pThis)
{
    sub_000000014128A300(pThis, &sub_00000001412D5700_Interface::Slot9);
}
