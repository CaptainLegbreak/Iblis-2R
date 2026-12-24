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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A repeated field's storage: freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Repeated_1412EDCC0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

// The repeated field's inline destructor, kept on the field's address like the tagged slot's.
inline void DestroyRepeated(Repeated_1412EDCC0* pRepeated)
{
    if (pRepeated->nCapacity >= 0)
    {
        void* pData = pRepeated->pData;
        sub_0000000140B3AC60()->Free(pData);
        pRepeated->pData = nullptr;
    }
}

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_00000001412EDCC0
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's inline destructor: destroys the held object (inline or on the heap), then resets the slot. Kept as a
// helper on the slot's address so the object pointer is not known non-null at the free below.
inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_00000001412EDCC0* pHeld = pTagged->bHeap ? (Held_00000001412EDCC0*)(pTagged->nValue & ~1ull) : (Held_00000001412EDCC0*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(pTagged);
    }
}

// The inlined class operator delete: frees through the global allocator.
inline void Release(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory != nullptr)
        pAllocator->Free(pMemory);
}

struct DynArray;
void sub_000000014005CC40(DynArray* pArray);   // 0x000000014005CC40

struct Object_00000001412EDCC0
{
    char aPad00[0x10];
    Tagged14005F1C0 tTagged;            // 0x10
    char aPad18[0x20];
    Repeated_1412EDCC0 tRepeated;       // 0x38
    char aMember50[0x10];               // 0x50
};

// Scalar deleting destructor: destroys the member, frees the repeated field's storage, destroys the held object (inline
// or on the heap) and resets its tagged slot, then frees the object when bit 0 of the flags is set.
// 0x00000001412EDCC0
Object_00000001412EDCC0* sub_00000001412EDCC0(Object_00000001412EDCC0* pObject, unsigned int nFlags)
{
    sub_000000014005CC40((DynArray*)pObject->aMember50);
    DestroyRepeated(&pObject->tRepeated);
    DestroyHeld(&pObject->tTagged);
    if (nFlags & 1)
        Release(pObject);
    return pObject;
}
