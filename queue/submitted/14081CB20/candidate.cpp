struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A repeated field's storage: freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Repeated_14081CB20
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

// The repeated field's inline destructor, kept on the field's address like the tagged slot's.
inline void DestroyRepeated(Repeated_14081CB20* pRepeated)
{
    if (pRepeated->nCapacity >= 0)
    {
        void* pData = pRepeated->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_000000014081CB20
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's inline destructor: destroys the held object (inline or on the heap), then resets the slot. Kept as a
// helper on the slot's address so the object pointer is not known non-null at the free below.
inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_000000014081CB20* pHeld = pTagged->bHeap ? (Held_000000014081CB20*)(pTagged->nValue & ~1ull) : (Held_000000014081CB20*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(pTagged);
    }
}

extern const char g_00000001417320E0[];   // 0x00000001417320E0

// A one-of field: case 3 owns a heap string or message freed through the engine allocator.
struct Oneof_14081CB20
{
    union
    {
        struct
        {
            void* pValue;          // 0x00
            void* pUnused08;       // 0x08
        };
        struct
        {
            void* apSlots[2];
        } tSlots;
    };
    int nCase;             // 0x10
    int nCachedSize;       // 0x14
};

// The one-of field's inline clear: frees the case-3 value, then resets the whole field.
inline void ClearOneof(Oneof_14081CB20* pOneof)
{
    if (pOneof->nCase == 3 && pOneof->pValue)
        sub_0000000140BB4BD0()->Free(pOneof->pValue);
    pOneof->tSlots = {};
    pOneof->nCase = 0;
    pOneof->nCachedSize = 0;
}

struct Object_000000014081CB20
{
    const void* pVtbl;                  // 0x00
    char aPad08[0x8];
    Repeated_14081CB20 tRepeated;       // 0x10
    char aPad28[0x10];
    Tagged14005F1C0 tTagged;            // 0x38
    char aPad40[0x28];
    Oneof_14081CB20 tOneof;             // 0x68
};

// Scalar deleting destructor: clears the one-of field, destroys the held object (inline or on the heap) and resets its
// tagged slot, frees the repeated field's storage, restores the base class's vtable, then frees the object when bit 0 of
// the flags is set.
// 0x000000014081CB20
Object_000000014081CB20* sub_000000014081CB20(Object_000000014081CB20* pObject, unsigned int nFlags)
{
    ClearOneof(&pObject->tOneof);
    DestroyHeld(&pObject->tTagged);
    DestroyRepeated(&pObject->tRepeated);
    pObject->pVtbl = g_00000001417320E0;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
