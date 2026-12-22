// Destructor body: destroys the object held in the small-buffer slot at +0x68 (inline, or on the heap when the slot's
// low bit is set) and releases the slot, clears the flag at +0x60, frees the owned buffer at +0x30, then the metadata
// member at +0x10, resetting the vtable at +0x08 to the base's.
struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

struct IAllocator_14110AAC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14110AAC0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs this unit's own view of the types; same registers and sizes

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Object_14110AAC0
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

// 0x000000014110AAC0
void sub_000000014110AAC0(Object_14110AAC0* pObject)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [&]() -> void
    {
        sub_0000000140069E80_Object* pHeld = pObject->tSlot.bHeap
            ? (sub_0000000140069E80_Object*)(pObject->tSlot.nValue & ~1ull)
            : (sub_0000000140069E80_Object*)&pObject->tSlot;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&pObject->tSlot);
        }
        pObject->bSet = false;
        if (pObject->nCapacity >= 0)
        {
            void* pData = pObject->pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
        pObject->pVtbl = (const void*)g_00000001417CBF80;
        sub_0000000140A7CCF0(&pObject->pMetadata);
        pObject->pVtbl = g_000000014176C5F0;
    }();
}
