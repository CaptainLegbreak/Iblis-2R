// A secondary-base thunk: settles the full object first, then forwards the three values to its inner object's handler.
struct Inner_0000000140A2C020
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13();
    virtual void Handle(int nA, int nB, int nC);
};

struct Object_0000000140A2C020
{
    char unk0x00[0x30];
    Inner_0000000140A2C020* pInner;   // 0x30
};

void sub_0000000140A377A0(Object_0000000140A2C020* pThis);   // 0x0000000140A377A0

// 0x0000000140A2C020
void sub_0000000140A2C020(void* pBase, int nA, int nB, int nC)
{
    Object_0000000140A2C020* pThis = (Object_0000000140A2C020*)((char*)pBase - 0x20);
    sub_0000000140A377A0(pThis);
    pThis->pInner->Handle(nA, nB, nC);
}
