struct Unk140A7CD10Source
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

struct Unk140A7CD10
{
    char unk0x00[0x150];
    Unk140A7CD10Source* pSource;            // 0x150
};

void sub_0000000140A7CB40(Unk140A7CD10* pThis, int nValue);   // 0x0000000140A7CB40

// 0x0000000140A7CD10
void sub_0000000140A7CD10(Unk140A7CD10* pThis)
{
    sub_0000000140A7CB40(pThis, pThis->pSource->GetValue());
}
