struct Listener_14130CF40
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

struct Owner_14130CF40
{
    char pad00[0xE0];
    Listener_14130CF40* pFirst;    // 0xE0
    char padE8[0x10];
    Listener_14130CF40* pSecond;   // 0xF8
    char pad100[0x50];
    unsigned long long nDepth;     // 0x150
};

// Drops one level of nesting and notifies both listeners.
// 0x000000014130CF40
void sub_000000014130CF40(Owner_14130CF40* pOwner)
{
    if (pOwner->nDepth)
        --pOwner->nDepth;
    pOwner->pFirst->Slot9();
    pOwner->pSecond->Slot4();
}
