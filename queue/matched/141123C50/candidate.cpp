// Destructor body: destroys the object held in the small-buffer slot at +0x40 (inline, or on the heap when the slot's
// low bit is set) and releases the slot, then the list at +0x20 and the metadata member at +0x10, resetting the vtable at +0x08 to the base's.
struct Held_141123C50
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pMember);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417D5A60[];   // 0x00000001417D5A60
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Object_141123C50
{
    void* pUnused00;                        // 0x00
    const void* pVtbl;                      // 0x08
    void* pMetadata;                        // 0x10
    char pad18[0x08];
    char tList20[0x20];                     // 0x20
    Tagged14005F1C0 tSlot;                  // 0x40
};

// 0x0000000141123C50
void sub_0000000141123C50(Object_141123C50* pObject)
{
    Held_141123C50* pHeld = pObject->tSlot.bHeap
        ? (Held_141123C50*)(pObject->tSlot.nValue & ~1ull)
        : (Held_141123C50*)&pObject->tSlot;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(&pObject->tSlot);
    }
    pObject->pVtbl = (const void*)((const char*)g_00000001417D5A60);
    sub_0000000140724520(reinterpret_cast<Array_140724520*>(pObject->tList20));
    sub_0000000140A7CCF0(&pObject->pMetadata);
    pObject->pVtbl = g_000000014176C5F0;
}
