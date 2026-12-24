extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Destructor body: the embedded message at +0x28 (its shared destructor, then its metadata, vtable reset to the
// base's), then the object held in the small-buffer slot at +0x00 (inline, or on the heap when the low bit is set)
// and the slot itself.
struct sub_0000000140064930_Object
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

struct Message_141133080
{
    void SharedDtor();   // 0x0000000141133080
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
};

void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* g_00000001416E4408[];   // 0x00000001416E4408
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Object_141066F20
{
    Tagged14005F1C0 tSlot;                  // 0x00
    char pad08[0x20];
    Message_141133080 tInner;                 // 0x28
};

// 0x0000000141066F20
void sub_0000000141066F20(Object_141066F20* pObject)
{
    pObject->tInner.pVtbl = (const void*)g_00000001416E4408;
    (&pObject->tInner)->SharedDtor();
    sub_0000000140A02FE0(&pObject->tInner.pMetadata);
    *(const void* volatile*)&pObject->tInner.pVtbl = g_000000014167F0C8;
    _ReadWriteBarrier();

    sub_0000000140064930_Object* pHeld = pObject->tSlot.bHeap
        ? (sub_0000000140064930_Object*)(pObject->tSlot.nValue & ~1ull)
        : (sub_0000000140064930_Object*)&pObject->tSlot;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(&pObject->tSlot);
    }
}
