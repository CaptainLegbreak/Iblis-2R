extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct sub_0000000140069E80_Slot;
void sub_000000014005F1C0(sub_0000000140069E80_Slot* pSlot);   // 0x000000014005F1C0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
void sub_00000001412107D0(void* pMember);   // 0x00000001412107D0
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern char g_000000014176C5F0[];   // 0x000000014176C5F0
struct IDestroyable1410E8A80 { virtual void Destroy(int bFree); };
struct TaggedTarget1410E8A80
{
    unsigned long long nTaggedTarget;
    IDestroyable1410E8A80* Get()
    {
        return (*(const unsigned char*)this & 1) ? (IDestroyable1410E8A80*)(nTaggedTarget & ~1ull) : (IDestroyable1410E8A80*)this;
    }
};
struct D2Object1410E8A80Strc
{
    TaggedTarget1410E8A80 Target;
    char pUnused08[0x20];
    char pMember28[0x38];
    const void* pVTable;
    char pMember[0x10];
};

// Member destructors: the object at +0x60 (inlined), the member at +0x28, then the tagged target slot.
// 0x00000001410E8A80
void sub_00000001410E8A80(D2Object1410E8A80Strc* pObject)
{
    *(const void* volatile*)&pObject->pVTable = (const void*)g_00000001417CBD98;
    sub_0000000140A7CCF0(pObject->pMember);
    *(const void* volatile*)&pObject->pVTable = (const void*)g_000000014176C5F0;
    sub_00000001412107D0(pObject->pMember28);
    if (IDestroyable1410E8A80* pTarget = pObject->Target.Get())
    {
        pTarget->Destroy(0);
        sub_000000014005F1C0((sub_0000000140069E80_Slot*)pObject);
    }
}
