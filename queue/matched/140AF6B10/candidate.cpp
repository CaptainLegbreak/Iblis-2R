// Asks the interface at +0x150 for a value (virtual slot 11) and passes it to sub_0000000140AF69C0.
struct Iface140AF6B10
{
    virtual int Slot0();
    virtual int Slot1();
    virtual int Slot2();
    virtual int Slot3();
    virtual int Slot4();
    virtual int Slot5();
    virtual int Slot6();
    virtual int Slot7();
    virtual int Slot8();
    virtual int Slot9();
    virtual int Slot10();
    virtual int Slot11();
};

struct Obj140AF6B10
{
    char unk0x000[0x150];
    Iface140AF6B10* pIface;   // +0x150
};

void sub_0000000140AF69C0(Obj140AF6B10* pThis, int nValue);   // 0x0000000140AF69C0

// 0x0000000140AF6B10
void sub_0000000140AF6B10(Obj140AF6B10* pThis)
{
    sub_0000000140AF69C0(pThis, pThis->pIface->Slot11());
}
