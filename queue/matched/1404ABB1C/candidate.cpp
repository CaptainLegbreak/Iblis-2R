// 0x00000001404ABB1C thunk vcall:C_1404ABB1C
struct C_1404ABB1C
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
};

void (C_1404ABB1C::*volatile gp_1404ABB1C)() = &C_1404ABB1C::Slot4;

