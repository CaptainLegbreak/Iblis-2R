extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct HeldObject
{
    virtual ~HeldObject();
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;        // 0x00: bit 0 set when the object is on the heap
    unsigned long long nValue;      // 0x00: the object's vtable when inline, else its address | 1
};

void sub_000000014005EF70(Tagged14005F1C0* pHolder);   // 0x000000014005EF70

struct Slot_141091400
{
    Tagged14005F1C0 tHolder;          // 0x00
    unsigned char aUnknown08[0x20];
    const void* volatile pMemberVtbl;   // 0x28, volatile keeps both vtable stores in place
    unsigned char aMember[0x10];        // 0x30
};

struct Object_141091400
{
    void* pVtbl;
    Slot_141091400 tSlot;               // 0x08
};

// Destroys the slot's member, then the object held by the small-buffer holder, and releases the holder's storage.
// 0x0000000141091400
void sub_0000000141091400(Object_141091400* pObject)
{
    Slot_141091400* pSlot = &pObject->tSlot;
    pSlot->pMemberVtbl = g_00000001416DE3E8;
    sub_0000000140A02FE0(pSlot->aMember);
    pSlot->pMemberVtbl = g_000000014167F0C8;
    Tagged14005F1C0* pHolder = &pSlot->tHolder;
    HeldObject* pHeld = pHolder->bHeap ? (HeldObject*)(pHolder->nValue & ~1ull) : (HeldObject*)pHolder;
    if (pHeld)
    {
        pHeld->~HeldObject();
        sub_000000014005EF70(pHolder);
    }
}
