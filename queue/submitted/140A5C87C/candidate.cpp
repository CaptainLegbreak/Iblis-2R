// 0x0000000140A5C87C thunk vcall:C_140A5C87C
struct C_140A5C87C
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

void (C_140A5C87C::*volatile gp_140A5C87C)() = &C_140A5C87C::Slot10;

