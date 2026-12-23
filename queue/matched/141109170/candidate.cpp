struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern void* g_00000001417CE390[];   // 0x00000001417CE390

// A message part: its vtable at +0x00, its metadata member at +0x08.
struct Part_141109170
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    char pad10[0x18];
};

// The middle part also owns a submessage at +0x18, except in the default instance.
struct OwnerPart_141109170
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    char pad10[8];
    sub_0000000140069E80_Object* pOwned;    // 0x18
    char pad20[8];
};
struct Message;
// The middle part's default instance.
extern Message* ChannelId_default_instance_;   // 0x0000000141E0F9B8

struct Object_141109170
{
    void* pUnused00;                        // 0x00
    Part_141109170 tFirst;                  // 0x08
    OwnerPart_141109170 tSecond;            // 0x30
    Part_141109170 tThird;                  // 0x58
    void* pUnused80;                        // 0x80
    Tagged14005F1C0 tSlot;                  // 0x88
};

// Destructor body: destroys the object in the small-buffer slot at +0x88 and releases the slot, then the three parts
// from last to first, each ending with the base's vtable.
// 0x0000000141109170
void sub_0000000141109170(Object_141109170* pObject)
{
    sub_0000000140069E80_Object* pHeld = pObject->tSlot.bHeap
        ? (sub_0000000140069E80_Object*)(pObject->tSlot.nValue & ~1ull)
        : (sub_0000000140069E80_Object*)&pObject->tSlot;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(&pObject->tSlot);
    }
    pObject->tThird.pVtbl = (const void*)g_00000001417CBF80;
    sub_0000000140A7CCF0(&pObject->tThird.pMetadata);
    OwnerPart_141109170* pSecond = &pObject->tSecond;
    if ((void*)pSecond != (void*)ChannelId_default_instance_)
    {
        pObject->tThird.pVtbl = g_000000014176C5F0;
        pSecond->pVtbl = (const char*)g_00000001417CE390;
        if (pSecond->pOwned)
            pSecond->pOwned->Destroy(1);
    }
    else
    {
        pObject->tThird.pVtbl = g_000000014176C5F0;
        pSecond->pVtbl = (const char*)g_00000001417CE390;
    }
    sub_0000000140A7CCF0(&pSecond->pMetadata);
    pSecond->pVtbl = g_000000014176C5F0;

    pObject->tFirst.pVtbl = (const void*)g_00000001417CBF80;
    sub_0000000140A7CCF0(&pObject->tFirst.pMetadata);
    pObject->tFirst.pVtbl = g_000000014176C5F0;
}
