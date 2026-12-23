// A secondary-base thunk: settles the full object first, then forwards the three values to its inner object's handler.
struct Inner_0000000140A2C070
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13();
    virtual void Handle(int nA, int nB, int nC);
};

struct Owner_140A38600
{
    char unk0x00[0x30];
    Inner_0000000140A2C070* pInner;   // 0x30
};

void sub_0000000140A38600(Owner_140A38600* pOwner);   // 0x0000000140A38600

// 0x0000000140A2C070
void sub_0000000140A2C070(void* pBase, int nA, int nB, int nC)
{
    Owner_140A38600* pThis = (Owner_140A38600*)((char*)pBase - 0x20);
    sub_0000000140A38600(pThis);
    pThis->pInner->Handle(nA, nB, nC);
}
