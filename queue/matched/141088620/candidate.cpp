struct HeldObject
{
    virtual ~HeldObject();
};

union SmallObjectHolder
{
    unsigned long long nStorage;    // 0x00: the object's vtable when inline, else its address | 1
    unsigned char nFlags;           // 0x00: bit 0 set when the object is on the heap
};

struct sub_0000000140064930_Slot
{
    unsigned long long nTagged;             // 0x00
};

void sub_000000014005EF70(sub_0000000140064930_Slot* pSlot);   // 0x000000014005EF70

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D1500[];   // 0x00000001416D1500

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x0000000141088620
Callable* sub_0000000141088620(SmallObjectHolder* pHolder, void* const* ppCapture)
{
    HeldObject* pObject = (pHolder->nFlags & 1) ? (HeldObject*)(pHolder->nStorage & ~1ull) : (HeldObject*)pHolder;
    if (pObject)
    {
        pObject->~HeldObject();
        sub_000000014005EF70((sub_0000000140064930_Slot*)pHolder);
    }
    Callable* pWhere = (Callable*)pHolder;
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pCapture = *ppCapture;
    pWhere->pVtbl = g_00000001416D1500;
    return pWhere;
}
