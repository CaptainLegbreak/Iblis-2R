// 0x00000001404ABB2C thunk vcall:C_1404ABB2C
struct C_1404ABB2C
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
};

void (C_1404ABB2C::*volatile gp_1404ABB2C)() = &C_1404ABB2C::Slot8;

