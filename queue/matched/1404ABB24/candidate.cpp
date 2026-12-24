// 0x00000001404ABB24 thunk vcall:C_1404ABB24
struct C_1404ABB24
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
};

void (C_1404ABB24::*volatile gp_1404ABB24)() = &C_1404ABB24::Slot6;

