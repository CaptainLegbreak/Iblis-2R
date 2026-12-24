// Destructor body: destroys the object held in the small-buffer slot at +0x68 (inline, or on the heap when the slot's
// low bit is set) and releases the slot, clears the flag at +0x60, frees the owned buffer at +0x30, then the metadata
// member at +0x10, resetting the vtable at +0x08 to the base's.
struct sub_0000000140064930_Object
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

struct IAllocator_141086700
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_141086700* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs this unit's own view of the types; same registers and sizes

void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Object_141086700
{
    void* pUnused00;                        // 0x00
    const void* pVtbl;                      // 0x08
    void* pMetadata;                        // 0x10
    char pad18[0x18];
    void* pData;                            // 0x30
    long long nSize;                        // 0x38
    long long nCapacity;                    // 0x40  negative: the buffer is not owned
    char pad48[0x18];
    bool bSet;                              // 0x60
    char pad61[7];
    Tagged14005F1C0 tSlot;                  // 0x68
};

// 0x0000000141086700
void sub_0000000141086700(Object_141086700* pObject)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [&]() -> void
    {
        sub_0000000140064930_Object* pHeld = pObject->tSlot.bHeap
            ? (sub_0000000140064930_Object*)(pObject->tSlot.nValue & ~1ull)
            : (sub_0000000140064930_Object*)&pObject->tSlot;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&pObject->tSlot);
        }
        pObject->bSet = false;
        if (pObject->nCapacity >= 0)
        {
            void* pData = pObject->pData;
            sub_0000000140B3AC60()->Free(pData);
        }
        pObject->pVtbl = (const void*)g_00000001416DE220;
        sub_0000000140A02FE0(&pObject->pMetadata);
        pObject->pVtbl = g_000000014167F0C8;
    }();
}
