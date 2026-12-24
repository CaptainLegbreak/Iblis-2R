// 0x0000000140EE5BE8 thunk vcall:C_140EE5BE8
struct C_140EE5BE8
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
};

void (C_140EE5BE8::*volatile gp_140EE5BE8)() = &C_140EE5BE8::Slot9;

