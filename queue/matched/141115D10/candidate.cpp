// Destructor body: destroys the object held in the small-buffer slot at +0x20 (inline, or on the heap when the slot's
// low bit is set) and releases the slot, then the message's metadata, resetting the vtable to the base's.
struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};

struct sub_0000000140069E80_Slot
{
    unsigned long long nTagged;             // 0x00
};

void sub_000000014005F1C0(sub_0000000140069E80_Slot* pSlot);   // 0x000000014005F1C0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern const char g_00000001417E4070[];   // 0x00000001417E4070
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Object_141115D10
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    char pad10[0x10];
    sub_0000000140069E80_Slot tSlot;        // 0x20
};

// 0x0000000141115D10
void sub_0000000141115D10(Object_141115D10* pObject)
{
    sub_0000000140069E80_Object* pHeld = (*(unsigned char*)&pObject->tSlot & 1)
        ? (sub_0000000140069E80_Object*)(pObject->tSlot.nTagged & ~1ull)
        : (sub_0000000140069E80_Object*)&pObject->tSlot;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(&pObject->tSlot);
    }
    pObject->pVtbl = g_00000001417E4070;
    sub_0000000140A7CCF0(&pObject->pMetadata);
    pObject->pVtbl = g_000000014176C5F0;
}
