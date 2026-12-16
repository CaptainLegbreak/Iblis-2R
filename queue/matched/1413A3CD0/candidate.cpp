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
struct Repeated_1413A3CD0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

// The repeated field's inline destructor, kept on the field's address like the tagged slot's.
inline void DestroyRepeated(Repeated_1413A3CD0* pRepeated)
{
    if (pRepeated->nCapacity >= 0)
    {
        void* pData = pRepeated->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_00000001413A3CD0
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's inline destructor: destroys the held object (inline or on the heap), then resets the slot. Kept as a
// helper on the slot's address so the object pointer is not known non-null at the free below.
inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_00000001413A3CD0* pHeld = pTagged->bHeap ? (Held_00000001413A3CD0*)(pTagged->nValue & ~1ull) : (Held_00000001413A3CD0*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(pTagged);
    }
}

// The inlined class operator delete: frees through the global allocator.
inline void Release(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory != nullptr)
        pAllocator->Free(pMemory);
}

struct Object_00000001413A3CD0
{
    char aPad00[0x10];
    Repeated_1413A3CD0 tRepeated;   // 0x10
    char aPad28[0x18];
    Tagged14005F1C0 tTagged;   // 0x40
};

// Scalar deleting destructor: destroys the held object (inline or on the heap) and resets its tagged slot, frees the
// repeated field's storage, then frees the object when bit 0 of the flags is set.
// 0x00000001413A3CD0
Object_00000001413A3CD0* sub_00000001413A3CD0(Object_00000001413A3CD0* pObject, unsigned int nFlags)
{
    DestroyHeld(&pObject->tTagged);
    DestroyRepeated(&pObject->tRepeated);
    if (nFlags & 1)
        Release(pObject);
    return pObject;
}

