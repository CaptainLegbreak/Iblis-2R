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
extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern void* g_00000001416E0F88[];   // 0x00000001416E0F88

// A message part: its vtable at +0x00, its metadata member at +0x08.
struct Part_1410846F0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    char pad10[0x18];
};

// The middle part also owns a submessage at +0x18, except in the default instance.
struct OwnerPart_1410846F0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    char pad10[8];
    sub_0000000140064930_Object* pOwned;    // 0x18
    char pad20[8];
};
struct Message;
// The middle part's default instance.
extern Message* ChannelId_default_instance_;   // 0x0000000141D207F0

struct Object_1410846F0
{
    void* pUnused00;                        // 0x00
    Part_1410846F0 tFirst;                  // 0x08
    OwnerPart_1410846F0 tSecond;            // 0x30
    Part_1410846F0 tThird;                  // 0x58
    Tagged14005F1C0 tSlot;                  // 0x80
};

// Destructor body: destroys the object in the small-buffer slot at +0x80 and releases the slot, then the three parts
// from last to first, each ending with the base's vtable.
// 0x00000001410846F0
void sub_00000001410846F0(Object_1410846F0* pObject)
{
    sub_0000000140064930_Object* pHeld = pObject->tSlot.bHeap
        ? (sub_0000000140064930_Object*)(pObject->tSlot.nValue & ~1ull)
        : (sub_0000000140064930_Object*)&pObject->tSlot;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(&pObject->tSlot);
    }
    pObject->tThird.pVtbl = (const void*)g_00000001416DE220;
    sub_0000000140A02FE0(&pObject->tThird.pMetadata);
    // non-original: the two vtable stores, written once per branch so they land after the default-instance compare
    OwnerPart_1410846F0* pSecond = &pObject->tSecond;
    if ((void*)pSecond != (void*)ChannelId_default_instance_)
    {
        pObject->tThird.pVtbl = g_000000014167F0C8;
        pSecond->pVtbl = (const char*)g_00000001416E0F88;
        if (pSecond->pOwned)
            pSecond->pOwned->Destroy(1);
    }
    else
    {
        pObject->tThird.pVtbl = g_000000014167F0C8;
        pSecond->pVtbl = (const char*)g_00000001416E0F88;
    }
    sub_0000000140A02FE0(&pSecond->pMetadata);
    pSecond->pVtbl = g_000000014167F0C8;

    pObject->tFirst.pVtbl = (const void*)g_00000001416DE220;
    sub_0000000140A02FE0(&pObject->tFirst.pMetadata);
    pObject->tFirst.pVtbl = g_000000014167F0C8;
}
