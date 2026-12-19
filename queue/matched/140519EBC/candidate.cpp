// 0x0000000140519EBC thunk vcall:C_140519EBC
struct C_140519EBC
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
};

void (C_140519EBC::*volatile gp_140519EBC)() = &C_140519EBC::Slot8;

