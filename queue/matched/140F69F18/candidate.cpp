// 0x0000000140F69F18 thunk vcall:C_140F69F18
struct C_140F69F18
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

void (C_140F69F18::*volatile gp_140F69F18)() = &C_140F69F18::Slot9;

