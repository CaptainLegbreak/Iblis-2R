struct sub_0000000140D38EC0_Child
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Update();
    unsigned char pad8[0x48];
    bool bActive;
};

struct sub_0000000140D38EC0_Owner
{
    unsigned char pad0[0x58];
    sub_0000000140D38EC0_Child** ppChildren;
    unsigned long long nChildren;
    unsigned char pad68[0x60];
    bool bDirty;
};

void sub_0000000140D391F0(sub_0000000140D38EC0_Owner* pOwner); // 0x0000000140D391F0

// 0x0000000140D38EC0
void sub_0000000140D38EC0(sub_0000000140D38EC0_Owner* pOwner)
{
    if (pOwner->bDirty)
        sub_0000000140D391F0(pOwner);
    sub_0000000140D38EC0_Child** ppEnd = pOwner->ppChildren + pOwner->nChildren;
    for (sub_0000000140D38EC0_Child** pp = pOwner->ppChildren; pp != ppEnd; ++pp)
    {
        if ((*pp)->bActive)
            (*pp)->Update();
    }
}
