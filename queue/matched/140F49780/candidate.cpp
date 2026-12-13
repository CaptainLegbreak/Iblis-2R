// Forwards virtual slot 2 to both children of a pair, when present.

struct PairChild
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
};

struct ChildPair
{
    char unk0x00[0x20];     // 0x00
    PairChild* pFirst;      // 0x20
    PairChild* pSecond;     // 0x28
};

// 0x0000000140F49780
void sub_0000000140F49780(ChildPair* pPair)
{
    if (pPair->pFirst)
    {
        pPair->pFirst->Slot2();
    }

    if (pPair->pSecond)
    {
        pPair->pSecond->Slot2();
    }
}
