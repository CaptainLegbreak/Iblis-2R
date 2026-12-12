struct Range_140A2AD60 { unsigned long long nA; unsigned long long nB; };
struct Target_140A2AD60 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9(int nIndex, Range_140A2AD60* pRange); };
struct Holder_140A2AD60 { void* p0; Target_140A2AD60* pTarget; };
// 0x0000000140A2AD60
void sub_0000000140A2AD60(void* pUnused, Holder_140A2AD60* pHolder)
{
    Range_140A2AD60 tRange;
    tRange.nA = 0;
    tRange.nB = 0;
    pHolder->pTarget->Slot9(0, &tRange);
}
