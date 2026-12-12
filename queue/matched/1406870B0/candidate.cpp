struct sub_00000001406870B0Iface
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(const void* pPair);
};

extern sub_00000001406870B0Iface* g_0000000141EF6910;   // 0x0000000141EF6910

struct sub_00000001406870B0Strc
{
    char pad0[0x9B8];
    struct Pair { void* pFirst; void* pSecond; } pair;
};

// 0x00000001406870B0
void sub_00000001406870B0(sub_00000001406870B0Strc* p)
{
    if (p->pair.pFirst && p->pair.pSecond && g_0000000141EF6910)
        g_0000000141EF6910->Slot4(&p->pair);
}
