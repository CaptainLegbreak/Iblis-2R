struct Unk1409D11D0Result
{
    __int64 n00;                            // 0x00
    __int64 n08;                            // 0x08
};

struct Unk1409D11D0Inner
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual Unk1409D11D0Result Slot5();
};

struct Unk1409D11D0
{
    char unk0x00[0x98];
    Unk1409D11D0Inner* pInner;              // 0x98

    Unk1409D11D0Result Get();
};

// 0x00000001409D11D0
Unk1409D11D0Result Unk1409D11D0::Get()
{
    return pInner->Slot5();
}
