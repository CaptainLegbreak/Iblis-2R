// 0x00000001404ABB48 thunk vcall:C_1404ABB48
struct C_1404ABB48
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};

void (C_1404ABB48::*volatile gp_1404ABB48)() = &C_1404ABB48::Slot3;

