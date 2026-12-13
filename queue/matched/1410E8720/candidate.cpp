// Destructor body: destroys the object held in the small-buffer slot at +0x28 (inline, or on the heap when the slot's
// low bit is set) and releases the slot, then the metadata member at +0x10, resetting the vtable at +0x08 to the base's.
struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Object_1410E8720
{
    void* pUnused00;                        // 0x00
    const void* pVtbl;                      // 0x08
    void* pMetadata;                        // 0x10
    char pad18[0x10];
    Tagged14005F1C0 tSlot;                  // 0x28
};

// 0x00000001410E8720
void sub_00000001410E8720(Object_1410E8720* pObject)
{
    sub_0000000140069E80_Object* pHeld = pObject->tSlot.bHeap
        ? (sub_0000000140069E80_Object*)(pObject->tSlot.nValue & ~1ull)
        : (sub_0000000140069E80_Object*)&pObject->tSlot;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(&pObject->tSlot);
    }
    pObject->pVtbl = (const void*)g_00000001417CBD98;
    sub_0000000140A7CCF0(&pObject->pMetadata);
    pObject->pVtbl = g_000000014176C5F0;
}
