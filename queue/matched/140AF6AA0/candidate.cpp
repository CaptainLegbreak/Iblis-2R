struct Unk140AF6AA0Source
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual int GetValue();   // +0x68
};

struct Unk140AF6AA0
{
    char unk0x00[0x150];
    Unk140AF6AA0Source* pSource;            // 0x150
};

void sub_0000000140AF68D0(Unk140AF6AA0* pThis, int nValue);   // 0x0000000140AF68D0

// 0x0000000140AF6AA0
void sub_0000000140AF6AA0(Unk140AF6AA0* pThis)
{
    sub_0000000140AF68D0(pThis, pThis->pSource->GetValue());
}
