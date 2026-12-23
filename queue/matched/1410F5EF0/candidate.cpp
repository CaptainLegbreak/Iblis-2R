extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct sub_0000000140069E80_Slot;
void sub_000000014005F1C0(sub_0000000140069E80_Slot* pSlot);   // 0x000000014005F1C0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417E0FB0[];   // 0x00000001417E0FB0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct IDestroyable1410F5EF0 { virtual void Destroy(int bFree); };
struct D2Object1410F5EF0Strc
{
    void* pUnused00;
    unsigned long long nTaggedTarget;
    char pUnused10[0x20];
    const void* pVTable;
    char pMember[0x10];
};

// Member destructors: the object at +0x30 (inlined), then the tagged target slot at +0x08.
// 0x00000001410F5EF0
void sub_00000001410F5EF0(D2Object1410F5EF0Strc* pObject)
{
    *(const void* volatile*)&pObject->pVTable = (const void*)g_00000001417E0FB0;
    sub_0000000140A7CCF0(pObject->pMember);
    *(const void* volatile*)&pObject->pVTable = (const void*)((char*)g_000000014176C5F0);
    _ReadWriteBarrier();
    IDestroyable1410F5EF0* pTarget = (*(const unsigned char*)&pObject->nTaggedTarget & 1)
        ? (IDestroyable1410F5EF0*)(pObject->nTaggedTarget & ~1ull)
        : (IDestroyable1410F5EF0*)&pObject->nTaggedTarget;
    if (pTarget)
    {
        pTarget->Destroy(0);
        sub_000000014005F1C0((sub_0000000140069E80_Slot*)&pObject->nTaggedTarget);
    }
}
