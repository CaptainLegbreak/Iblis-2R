struct sub_0000000140C586E0_Child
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

struct sub_0000000140C586E0_Owner
{
    unsigned char pad0[0x58];
    sub_0000000140C586E0_Child** ppChildren;
    unsigned long long nChildren;
};

extern bool g_0000000141DCF25F;   // 0x0000000141DCF25F
// iblis: differs the same objects under the type names this unit uses
void sub_0000000140C58970(sub_0000000140C586E0_Owner* pOwner); // 0x0000000140C58970
// iblis: differs the same objects under the type names this unit uses

// 0x0000000140C586E0
void sub_0000000140C586E0(sub_0000000140C586E0_Owner* pOwner)
{
    if (g_0000000141DCF25F)
        sub_0000000140C58970(pOwner);
    sub_0000000140C586E0_Child** ppEnd = pOwner->ppChildren + pOwner->nChildren;
    for (sub_0000000140C586E0_Child** pp = pOwner->ppChildren; pp != ppEnd; ++pp)
    {
        if ((*pp)->bActive)
            (*pp)->Update();
    }
}
