// 0x0000000140519EAC thunk vcall:C_140519EAC
struct C_140519EAC
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
};

void (C_140519EAC::*volatile gp_140519EAC)() = &C_140519EAC::Slot4;

