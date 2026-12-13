struct HeldObject
{
    virtual ~HeldObject();
};

union SmallObjectHolder
{
    unsigned long long nStorage;    // 0x00: the object's vtable when inline, else its address | 1
    unsigned char nFlags;           // 0x00: bit 0 set when the object is on the heap
};

struct sub_0000000140069E80_Slot
{
    unsigned long long nTagged;             // 0x00
};

void sub_000000014005F1C0(sub_0000000140069E80_Slot* pSlot);   // 0x000000014005F1C0

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BEF28[];   // 0x00000001417BEF28

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x000000014110C9E0
Callable* sub_000000014110C9E0(SmallObjectHolder* pHolder, void* const* ppCapture)
{
    HeldObject* pObject = (pHolder->nFlags & 1) ? (HeldObject*)(pHolder->nStorage & ~1ull) : (HeldObject*)pHolder;
    if (pObject)
    {
        pObject->~HeldObject();
        sub_000000014005F1C0((sub_0000000140069E80_Slot*)pHolder);
    }
    Callable* pWhere = (Callable*)pHolder;
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture = *ppCapture;
    pWhere->pVtbl = g_00000001417BEF28;
    return pWhere;
}
