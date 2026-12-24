struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(const void* pPair);
};

extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct sub_00000001406176D0Strc
{
    char pad0[0x9B8];
    struct Pair { void* pFirst; void* pSecond; } pair;
};

// 0x00000001406176D0
void sub_00000001406176D0(sub_00000001406176D0Strc* p)
{
    if (p->pair.pFirst && p->pair.pSecond && g_0000000141E076A8)
        g_0000000141E076A8->Slot4(&p->pair);
}
