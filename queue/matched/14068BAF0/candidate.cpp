struct Range_14068BAF0 { void* pBegin; void* pEnd; };
struct Listener_14068BAF0 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(Range_14068BAF0* pRange); };
struct Object_14068BAF0 { char unk0x00[0x9B8]; Range_14068BAF0 tRange; };
extern Listener_14068BAF0* g_0000000141EF6910;   // 0x0000000141EF6910
void sub_000000014068B8C0(Object_14068BAF0* pObject);   // 0x000000014068B8C0
// 0x000000014068BAF0
void sub_000000014068BAF0(Object_14068BAF0* pObject)
{
    sub_000000014068B8C0(pObject);
    if (pObject->tRange.pBegin && pObject->tRange.pEnd && g_0000000141EF6910)
        g_0000000141EF6910->Slot4(&pObject->tRange);
}
