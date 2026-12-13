extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct HeldObject
{
    virtual ~HeldObject();
};

union SmallObjectHolder
{
    unsigned long long nStorage;    // 0x00: the object's vtable when inline, else its address | 1
    unsigned char nFlags;           // 0x00: bit 0 set when the object is on the heap
};

void sub_000000014005F1C0(SmallObjectHolder* pHolder);   // 0x000000014005F1C0

struct Slot_141115960
{
    SmallObjectHolder tHolder;          // 0x00
    unsigned char aUnknown08[0x20];
    const void* volatile pMemberVtbl;   // 0x28, volatile keeps both vtable stores in place
    unsigned char aMember[0x10];        // 0x30
};

struct Object_141115960
{
    void* pVtbl;
    Slot_141115960 tSlot;               // 0x08
};

// Destroys the slot's member, then the object held by the small-buffer holder, and releases the holder's storage.
// 0x0000000141115960
void sub_0000000141115960(Object_141115960* pObject)
{
    Slot_141115960* pSlot = &pObject->tSlot;
    pSlot->pMemberVtbl = g_00000001417CBD98;
    sub_0000000140A7CCF0(pSlot->aMember);
    pSlot->pMemberVtbl = g_000000014176C5F0;
    SmallObjectHolder* pHolder = &pSlot->tHolder;
    HeldObject* pHeld = (pHolder->nFlags & 1) ? (HeldObject*)(pHolder->nStorage & ~1ull) : (HeldObject*)pHolder;
    if (pHeld)
    {
        pHeld->~HeldObject();
        sub_000000014005F1C0(pHolder);
    }
}
