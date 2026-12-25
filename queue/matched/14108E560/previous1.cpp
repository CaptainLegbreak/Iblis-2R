// Destructor: destroys the object held in the tagged slot at +0x20 and releases the slot, then runs the base
// destructors (vtable 0x1416F6AC8 with its member at +0x10, then the root vtable 0x14167F0C8).
struct IOwned14008DC40
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* g_00000001416F6AC8[];   // 0x00000001416F6AC8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Object_000000014108E560
{
    char aUnk00[0x08];
    void** volatile pVtbl;    // +0x08
    char aBase[0x10];         // +0x10
    Tagged14005F1C0 tSlot;    // +0x20
};

// 0x000000014108E560
void sub_000000014108E560(Object_000000014108E560* pThis)
{
    IOwned14008DC40* pOwned = pThis->tSlot.bHeap ? (IOwned14008DC40*)(pThis->tSlot.nValue & ~1ull) : (IOwned14008DC40*)&pThis->tSlot;
    if (pOwned)
    {
        pOwned->Destroy(0);
        sub_000000014005EF70(&pThis->tSlot);
    }
    pThis->pVtbl = g_00000001416F6AC8;
    sub_0000000140A02FE0(pThis->aBase);
    pThis->pVtbl = (void**)g_000000014167F0C8;
}
