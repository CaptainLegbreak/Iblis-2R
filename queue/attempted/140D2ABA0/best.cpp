// Source by chat 2r-uct3 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct sub_0000000140D2ABA0_Child
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Refresh();
    unsigned char pad8[0x49];
    bool bVisible;
};

struct sub_0000000140D2ABA0_Owner
{
    unsigned char pad0[0x51];
    bool bVisible;
    unsigned char pad52[6];
    sub_0000000140D2ABA0_Child** ppChildren;
    unsigned long long nChildren;
};

extern bool g_0000000141F58E4F; // 0x0000000141F58E4F

// 0x0000000140D2ABA0
void sub_0000000140D2ABA0(sub_0000000140D2ABA0_Owner* pOwner)
{
    if (!pOwner->bVisible)
    {
        g_0000000141F58E4F = true;
        return;
    }
    g_0000000141F58E4F = true;
    sub_0000000140D2ABA0_Child** ppEnd = pOwner->ppChildren + pOwner->nChildren;
    for (sub_0000000140D2ABA0_Child** pp = pOwner->ppChildren; pp != ppEnd; ++pp)
    {
        if ((*pp)->bVisible)
            (*pp)->Refresh();
    }
}
