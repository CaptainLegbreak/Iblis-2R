// 0x0000000140519EE0 thunk vcall:C_140519EE0
struct C_140519EE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
};

void (C_140519EE0::*volatile gp_140519EE0)() = &C_140519EE0::Slot5;

