struct Unk140A43EC0Result
{
    __int64 n00;                            // 0x00
    __int64 n08;                            // 0x08
};

struct Unk140A43EC0Inner
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual Unk140A43EC0Result Slot5();
};

struct Unk140A43EC0
{
    char unk0x00[0x98];
    Unk140A43EC0Inner* pInner;              // 0x98

    Unk140A43EC0Result Get();
};

// 0x0000000140A43EC0
Unk140A43EC0Result Unk140A43EC0::Get()
{
    return pInner->Slot5();
}
