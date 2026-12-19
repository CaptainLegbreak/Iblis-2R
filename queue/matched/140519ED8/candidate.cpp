// 0x0000000140519ED8 thunk vcall:C_140519ED8
struct C_140519ED8
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};

void (C_140519ED8::*volatile gp_140519ED8)() = &C_140519ED8::Slot3;

