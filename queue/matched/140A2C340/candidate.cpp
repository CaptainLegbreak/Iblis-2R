// Settles the object first, then forwards the three values to its inner object's handler.
struct Inner_0000000140A2C340
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13();
    virtual void Handle(int nA, int nB, int nC);
};

struct Object_0000000140A2C340
{
    char unk0x00[0x30];
    Inner_0000000140A2C340* pInner;   // 0x30
};

void sub_0000000140A38B30(Object_0000000140A2C340* pThis);   // 0x0000000140A38B30
// iblis: differs this unit's own view of the types; same registers and sizes

// 0x0000000140A2C340
int sub_0000000140A2C340(Object_0000000140A2C340* pThis, int nA, int nB, int nC)
{
    // non-original: a lambda around the body with copies of the first two; it gives the parameters the original's registers
    return [pThis, nA, &nB, &nC]() mutable -> int
    {
        auto& pObject = pThis;
        sub_0000000140A38B30(pObject);
        pObject->pInner->Handle(nA, nB, nC);
        return -1;
    }();
}
