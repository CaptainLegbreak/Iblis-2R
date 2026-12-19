// 0x0000000140519EE8 thunk vcall:C_140519EE8
struct C_140519EE8
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
};

void (C_140519EE8::*volatile gp_140519EE8)() = &C_140519EE8::Slot7;

