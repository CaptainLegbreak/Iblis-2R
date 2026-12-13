struct sub_0000000140B18610Iface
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
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual int Slot16(int nId, bool bFlag);
};

struct sub_0000000140B18610Strc
{
    char pad0[0xC];
    int nResult;
    int nId;
};

// 0x0000000140B18610
void sub_0000000140B18610(sub_0000000140B18610Strc* p, sub_0000000140B18610Iface* pIface)
{
    p->nResult = pIface->Slot16(p->nId, true);
}
