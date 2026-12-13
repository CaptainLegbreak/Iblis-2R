// Forwards the two values at +0x10 and +0x18 to virtual slot 11 of the member at +0x210 of the owner; returns 0.
struct Iface141379680
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10();
    virtual void Slot11(void* pFirst, void* pSecond);
};

struct Owner141379680
{
    char unk0x000[0x210];
    Iface141379680 member;   // +0x210
};

struct Obj141379680
{
    void* pUnk0;              // +0x00
    Owner141379680* pOwner;   // +0x08
    void* pFirst;             // +0x10
    void* pSecond;            // +0x18
};

// 0x0000000141379680
int sub_0000000141379680(Obj141379680* pThis)
{
    pThis->pOwner->member.Slot11(pThis->pFirst, pThis->pSecond);
    return 0;
}
