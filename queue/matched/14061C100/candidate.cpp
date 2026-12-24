struct Range_14061C100 { void* pBegin; void* pEnd; };
struct UI { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(Range_14061C100* pRange); };
struct Edit_14061BED0 { char unk0x00[0x9B8]; Range_14061C100 tRange; };
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
void sub_000000014061BED0(Edit_14061BED0* pEdit);   // 0x000000014061BED0
// 0x000000014061C100
void sub_000000014061C100(Edit_14061BED0* pObject)
{
    sub_000000014061BED0(pObject);
    if (pObject->tRange.pBegin && pObject->tRange.pEnd && g_0000000141E076A8)
        g_0000000141E076A8->Slot4(&pObject->tRange);
}
