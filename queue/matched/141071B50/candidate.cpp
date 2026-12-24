extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct sub_0000000140064930_Slot;
void sub_000000014005EF70(sub_0000000140064930_Slot* pSlot);   // 0x000000014005EF70
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* g_00000001416F3A18[];   // 0x00000001416F3A18
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct IDestroyable1410F5EF0 { virtual void Destroy(int bFree); };
struct D2Object141071B50Strc
{
    void* pUnused00;
    unsigned long long nTaggedTarget;
    char pUnused10[0x20];
    const void* pVTable;
    char pMember[0x10];
};

// Member destructors: the object at +0x30 (inlined), then the tagged target slot at +0x08.
// 0x0000000141071B50
void sub_0000000141071B50(D2Object141071B50Strc* pObject)
{
    *(const void* volatile*)&pObject->pVTable = (const void*)g_00000001416F3A18;
    sub_0000000140A02FE0(pObject->pMember);
    *(const void* volatile*)&pObject->pVTable = (const void*)((char*)g_000000014167F0C8);
    _ReadWriteBarrier();
    IDestroyable1410F5EF0* pTarget = (*(const unsigned char*)&pObject->nTaggedTarget & 1)
        ? (IDestroyable1410F5EF0*)(pObject->nTaggedTarget & ~1ull)
        : (IDestroyable1410F5EF0*)&pObject->nTaggedTarget;
    if (pTarget)
    {
        pTarget->Destroy(0);
        sub_000000014005EF70((sub_0000000140064930_Slot*)&pObject->nTaggedTarget);
    }
}
