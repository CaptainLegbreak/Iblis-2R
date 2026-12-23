// Asks the interface at +0x150 for a value (virtual slot 12) and passes it to sub_0000000140AF68D0.
struct Iface140AF6BF0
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
    virtual int Slot12();
};

struct Unk140AF6AA0
{
    char unk0x000[0x150];
    Iface140AF6BF0* pIface;   // +0x150
};

void sub_0000000140AF68D0(Unk140AF6AA0* pThis, int nValue);   // 0x0000000140AF68D0

// 0x0000000140AF6BF0
void sub_0000000140AF6BF0(Unk140AF6AA0* pThis)
{
    sub_0000000140AF68D0(pThis, pThis->pIface->Slot12());
}
