// 0x0000000141372C84 thunk vcall:C_141372C84
struct C_141372C84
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
    virtual void Slot11();
};

void (C_141372C84::*volatile gp_141372C84)() = &C_141372C84::Slot11;

