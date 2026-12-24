struct sub_00000001412DE030_Interface
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot7();
};

void sub_000000014128A300(void* pThis, void (sub_00000001412DE030_Interface::*pMethod)());   // 0x000000014128A300
// iblis: differs the same parameters, under the types this unit uses

// 0x00000001412DE030
void sub_00000001412DE030(void* pThis)
{
    sub_000000014128A300(pThis, &sub_00000001412DE030_Interface::Slot7);
}
