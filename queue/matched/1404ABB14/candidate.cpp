// 0x00000001404ABB14 thunk vcall:C_1404ABB14
struct C_1404ABB14
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
};

void (C_1404ABB14::*volatile gp_1404ABB14)() = &C_1404ABB14::Slot2;

