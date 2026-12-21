// 0x0000000140519ED0 thunk vcall:C_140519ED0
struct C_140519ED0
{
    virtual void Slot0();
    virtual void Slot1();
};

void (C_140519ED0::*volatile gp_140519ED0)() = &C_140519ED0::Slot1;
