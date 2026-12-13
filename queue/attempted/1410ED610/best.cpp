struct sub_0000000140069E80_Slot;
void sub_000000014005F1C0(sub_0000000140069E80_Slot* pSlot);   // 0x000000014005F1C0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
void sub_0000000140C0A610(void* pMember);   // 0x0000000140C0A610
extern void* g_00000001417D2E00[];   // 0x00000001417D2E00
extern char g_000000014176C5F0[];   // 0x000000014176C5F0
struct IDestroyable1410ED610 { virtual void Destroy(int bFree); };
struct D2Object1410ED610Strc
{
    unsigned long long nTaggedTarget;
    char pUnused08[0x20];
    char pMember28[0x18];
    const void* pVTable;
    char pMember[0x10];
};

// Member destructors: the object at +0x40 (inlined), the member at +0x28, then the tagged target slot.
// 0x00000001410ED610
void sub_00000001410ED610(D2Object1410ED610Strc* pObject)
{
    *(const void* volatile*)&pObject->pVTable = (const void*)g_00000001417D2E00;
    sub_0000000140A7CCF0(pObject->pMember);
    *(const void* volatile*)&pObject->pVTable = (const void*)g_000000014176C5F0;
    sub_0000000140C0A610(pObject->pMember28);
    IDestroyable1410ED610* pTarget = (*(const unsigned char*)pObject & 1)
        ? (IDestroyable1410ED610*)(pObject->nTaggedTarget & ~1ull)
        : (IDestroyable1410ED610*)pObject;
    if (!pTarget)
    {
        return;
    }
    pTarget->Destroy(0);
    sub_000000014005F1C0((sub_0000000140069E80_Slot*)pObject);
}
