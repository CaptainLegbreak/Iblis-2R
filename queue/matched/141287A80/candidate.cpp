struct Listener_141287A80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
};

struct Owner_141287A80
{
    char pad00[0xE0];
    Listener_141287A80* pFirst;    // 0xE0
    char padE8[0x10];
    Listener_141287A80* pSecond;   // 0xF8
    char pad100[0x50];
    unsigned long long nDepth;     // 0x150
};

// Drops one level of nesting and notifies both listeners.
// 0x0000000141287A80
void sub_0000000141287A80(Owner_141287A80* pOwner)
{
    if (pOwner->nDepth)
        --pOwner->nDepth;
    pOwner->pFirst->Slot9();
    pOwner->pSecond->Slot4();
}
