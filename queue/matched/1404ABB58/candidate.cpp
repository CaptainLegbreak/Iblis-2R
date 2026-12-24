// 0x00000001404ABB58 thunk vcall:C_1404ABB58
struct C_1404ABB58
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

void (C_1404ABB58::*volatile gp_1404ABB58)() = &C_1404ABB58::Slot7;

