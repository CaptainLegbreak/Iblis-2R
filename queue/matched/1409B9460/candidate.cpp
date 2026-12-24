// A secondary-base thunk: settles the full object first, then forwards the three values to its inner object's handler.
struct Inner_00000001409B9460
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13();
    virtual void Handle(int nA, int nB, int nC);
};

struct Owner_1409C5910
{
    char unk0x00[0x30];
    Inner_00000001409B9460* pInner;   // 0x30
};

void sub_00000001409C5910(Owner_1409C5910* pOwner);   // 0x00000001409C5910

// 0x00000001409B9460
void sub_00000001409B9460(void* pBase, int nA, int nB, int nC)
{
    Owner_1409C5910* pThis = (Owner_1409C5910*)((char*)pBase - 0x20);
    sub_00000001409C5910(pThis);
    pThis->pInner->Handle(nA, nB, nC);
}
