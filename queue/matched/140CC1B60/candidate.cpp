struct sub_0000000140CC1B60_Child
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Render();
    unsigned char pad8[0x48];
    bool bActive;
};

struct sub_0000000140CC1B60_Owner
{
    unsigned char pad0[0x58];
    sub_0000000140CC1B60_Child** ppChildren;
    unsigned long long nChildren;
};

extern void* g_0000000141EF6918; // 0x0000000141EF6918
struct Table_1670A0;
void sub_00000001401670A0(Table_1670A0*p,unsigned long long key);   // 0x00000001401670A0

// 0x0000000140CC1B60
void sub_0000000140CC1B60(sub_0000000140CC1B60_Owner* pOwner)
{
    sub_00000001401670A0((Table_1670A0*)g_0000000141EF6918, 0x7D8F57E3857C067Dull);
    sub_0000000140CC1B60_Child** ppEnd = pOwner->ppChildren + pOwner->nChildren;
    for (sub_0000000140CC1B60_Child** pp = pOwner->ppChildren; pp != ppEnd; ++pp)
    {
        if ((*pp)->bActive)
            (*pp)->Render();
    }
}
