struct Listener_140F49840
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
};

struct Owner_140F49840
{
    char _pad00[0x20];
    Listener_140F49840* pFirst;     // 0x20
    Listener_140F49840* pSecond;    // 0x28
};

// 0x0000000140F49840
void sub_0000000140F49840(Owner_140F49840* pOwner)
{
    if (pOwner->pFirst)
    {
        pOwner->pFirst->Slot5();
    }
    if (pOwner->pSecond)
    {
        pOwner->pSecond->Slot5();
    }
}
