// 0x0000000140519EA4 thunk vcall:C_140519EA4
struct C_140519EA4
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
};

void (C_140519EA4::*volatile gp_140519EA4)() = &C_140519EA4::Slot2;

