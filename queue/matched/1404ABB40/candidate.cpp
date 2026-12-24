// 0x00000001404ABB40 thunk vcall:C_1404ABB40
struct C_1404ABB40
{
    virtual void Slot0();
    virtual void Slot1();
};

void (C_1404ABB40::*volatile gp_1404ABB40)() = &C_1404ABB40::Slot1;
