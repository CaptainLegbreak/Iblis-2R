// 0x0000000140519EB4 thunk vcall:C_140519EB4
struct C_140519EB4
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
};

void (C_140519EB4::*volatile gp_140519EB4)() = &C_140519EB4::Slot6;

