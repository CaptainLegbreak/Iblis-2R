class sub_0000000141295070_Iface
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

struct sub_0000000141295070_Owner
{
    char pad[0x10];
    int nValue;
    sub_0000000141295070_Iface* pTarget;
};

// 0x0000000141295070
void sub_0000000141295070(sub_0000000141295070_Owner* pOwner)
{
    pOwner->pTarget->Slot8(pOwner->nValue);
}
