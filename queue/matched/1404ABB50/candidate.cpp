// 0x00000001404ABB50 thunk vcall:C_1404ABB50
struct C_1404ABB50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
};

void (C_1404ABB50::*volatile gp_1404ABB50)() = &C_1404ABB50::Slot5;

