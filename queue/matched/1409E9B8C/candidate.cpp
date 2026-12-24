// 0x00000001409E9B8C thunk vcall:C_1409E9B8C
struct C_1409E9B8C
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
    virtual void Slot10();
};

void (C_1409E9B8C::*volatile gp_1409E9B8C)() = &C_1409E9B8C::Slot10;

