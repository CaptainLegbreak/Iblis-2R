struct Range_1409B8150 { unsigned long long nA; unsigned long long nB; };
struct Target_1409B8150 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9(int nIndex, Range_1409B8150* pRange); };
struct Holder_1409B8150 { void* p0; Target_1409B8150* pTarget; };
// 0x00000001409B8150
void sub_00000001409B8150(void* pUnused, Holder_1409B8150* pHolder)
{
    Range_1409B8150 tRange;
    tRange.nA = 0;
    tRange.nB = 0;
    pHolder->pTarget->Slot9(0, &tRange);
}
