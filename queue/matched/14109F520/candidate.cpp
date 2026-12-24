// Destructor body: destroys the object held in the small-buffer slot at +0x40 (inline, or on the heap when the slot's
// low bit is set) and releases the slot, then the list at +0x20 and the metadata member at +0x10, resetting the vtable at +0x08 to the base's.
struct Held_14109F520
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pMember);   // 0x00000001406B4820
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* g_00000001416E83D8[];   // 0x00000001416E83D8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Object_14109F520
{
    void* pUnused00;                        // 0x00
    const void* pVtbl;                      // 0x08
    void* pMetadata;                        // 0x10
    char pad18[0x08];
    char tList20[0x20];                     // 0x20
    Tagged14005F1C0 tSlot;                  // 0x40
};

// 0x000000014109F520
void sub_000000014109F520(Object_14109F520* pObject)
{
    Held_14109F520* pHeld = pObject->tSlot.bHeap
        ? (Held_14109F520*)(pObject->tSlot.nValue & ~1ull)
        : (Held_14109F520*)&pObject->tSlot;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(&pObject->tSlot);
    }
    pObject->pVtbl = (const void*)((const char*)g_00000001416E83D8);
    sub_00000001406B4820(reinterpret_cast<Array_1406B4820*>(pObject->tList20));
    sub_0000000140A02FE0(&pObject->pMetadata);
    pObject->pVtbl = g_000000014167F0C8;
}
