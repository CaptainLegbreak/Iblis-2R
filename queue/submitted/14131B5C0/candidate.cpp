class sub_000000014131B5C0_Iface
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8(int nValue);
};

struct sub_000000014131B5C0_Owner
{
    char pad[0x10];
    int nValue;
    sub_000000014131B5C0_Iface* pTarget;
};

// 0x000000014131B5C0
void sub_000000014131B5C0(sub_000000014131B5C0_Owner* pOwner)
{
    pOwner->pTarget->Slot8(pOwner->nValue);
}
