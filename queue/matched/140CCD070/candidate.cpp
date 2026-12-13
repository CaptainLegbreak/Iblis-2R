struct sub_0000000140CCD070_Child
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

struct sub_0000000140CCD070_Owner
{
    unsigned char pad0[0x58];
    sub_0000000140CCD070_Child** ppChildren;
    unsigned long long nChildren;
};

void sub_0000000140CCD690(sub_0000000140CCD070_Owner* pOwner); // 0x0000000140CCD690
void sub_0000000140CCF390(sub_0000000140CCD070_Owner* pOwner); // 0x0000000140CCF390

// 0x0000000140CCD070
void sub_0000000140CCD070(sub_0000000140CCD070_Owner* pOwner)
{
    sub_0000000140CCD690(pOwner);
    sub_0000000140CCF390(pOwner);
    sub_0000000140CCD070_Child** ppEnd = pOwner->ppChildren + pOwner->nChildren;
    for (sub_0000000140CCD070_Child** pp = pOwner->ppChildren; pp != ppEnd; ++pp)
    {
        if ((*pp)->bActive)
            (*pp)->Update();
    }
}
