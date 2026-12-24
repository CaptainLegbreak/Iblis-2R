// Destructor body: destroys the object held in the small-buffer slot at +0x28 (inline, or on the heap when the slot's
// low bit is set) and releases the slot, then destroys the message at +0x08: deletes its owned submessage unless it is
// the default instance, destroys its members and resets its vtable to the base's.
struct sub_0000000140064930_Object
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
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Owned
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};
struct Deletable_00000001406A4420
{
    const void* pVtbl;
    char aMembers[0x10];
    struct Owned* pOwned;   // 0x18
};
extern void* g_00000001416EDEA0[];   // 0x00000001416EDEA0
extern Deletable_00000001406A4420* g_0000000141D20BD0;   // 0x0000000141D20BD0
// iblis: differs the default instance of this message, compared with the message being destroyed

struct Holder_141082B60
{
    void* pUnused00;                        // 0x00
    Deletable_00000001406A4420 tMessage;                        // 0x08
    Tagged14005F1C0 tSlot;                  // 0x28
};

// 0x0000000141082B60
void sub_0000000141082B60(Holder_141082B60* pObject)
{
    sub_0000000140064930_Object* pHeld = pObject->tSlot.bHeap
        ? (sub_0000000140064930_Object*)(pObject->tSlot.nValue & ~1ull)
        : (sub_0000000140064930_Object*)&pObject->tSlot;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(&pObject->tSlot);
    }
    Deletable_00000001406A4420* pMessage = &pObject->tMessage;
    if (pMessage != g_0000000141D20BD0)
    {
        pMessage->pVtbl = g_00000001416EDEA0;
        if (pMessage->pOwned)
            pMessage->pOwned->DeletingDestructor(1);
    }
    else
        pMessage->pVtbl = g_00000001416EDEA0;
    sub_0000000140A02FE0(&pMessage->aMembers[0x0]);
    pMessage->pVtbl = g_000000014167F0C8;
}
