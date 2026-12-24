struct sub_0000000140C52050_Child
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

struct sub_0000000140C52050_Owner
{
    unsigned char pad0[0x58];
    sub_0000000140C52050_Child** ppChildren;
    unsigned long long nChildren;
};

void sub_0000000140C525B0(sub_0000000140C52050_Owner* pOwner); // 0x0000000140C525B0
void sub_0000000140C54310(sub_0000000140C52050_Owner* pOwner); // 0x0000000140C54310

// 0x0000000140C52050
void sub_0000000140C52050(sub_0000000140C52050_Owner* pOwner)
{
    sub_0000000140C525B0(pOwner);
    sub_0000000140C54310(pOwner);
    sub_0000000140C52050_Child** ppEnd = pOwner->ppChildren + pOwner->nChildren;
    for (sub_0000000140C52050_Child** pp = pOwner->ppChildren; pp != ppEnd; ++pp)
    {
        if ((*pp)->bActive)
            (*pp)->Update();
    }
}
