// Asks the interface at +0x150 for a value (virtual slot 12) and passes it to sub_0000000140A7CB40.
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

struct Unk140A7CD10
{
    char unk0x000[0x150];
    Iface140AF6BF0* pIface;   // +0x150
};

void sub_0000000140A7CB40(Unk140A7CD10* pThis, int nValue);   // 0x0000000140A7CB40

// 0x0000000140A7CE60
void sub_0000000140A7CE60(Unk140A7CD10* pThis)
{
    sub_0000000140A7CB40(pThis, pThis->pIface->Slot12());
}
