extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Destructor body: the embedded message at +0x28 (its shared destructor, then its metadata, vtable reset to the
// base's), then the object held in the small-buffer slot at +0x00 (inline, or on the heap when the low bit is set)
// and the slot itself.
struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

struct Inner_1410EB1F0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
void sub_00000001411B7740(Inner_1410EB1F0* pInner);   // 0x00000001411B7740
extern void* g_00000001417D1BC0[];   // 0x00000001417D1BC0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Object_1410EB1F0
{
    Tagged14005F1C0 tSlot;                  // 0x00
    char pad08[0x20];
    Inner_1410EB1F0 tInner;                 // 0x28
};

// 0x00000001410EB1F0
void sub_00000001410EB1F0(Object_1410EB1F0* pObject)
{
    pObject->tInner.pVtbl = (const void*)g_00000001417D1BC0;
    sub_00000001411B7740(&pObject->tInner);
    sub_0000000140A7CCF0(&pObject->tInner.pMetadata);
    *(const void* volatile*)&pObject->tInner.pVtbl = g_000000014176C5F0;
    _ReadWriteBarrier();

    sub_0000000140069E80_Object* pHeld = pObject->tSlot.bHeap
        ? (sub_0000000140069E80_Object*)(pObject->tSlot.nValue & ~1ull)
        : (sub_0000000140069E80_Object*)&pObject->tSlot;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(&pObject->tSlot);
    }
}
