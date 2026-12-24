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

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_00000001412EB920
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's inline destructor: destroys the held object (inline or on the heap), then resets the slot. Kept as a
// helper on the slot's address so the object pointer is not known non-null at the free below.
inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_00000001412EB920* pHeld = pTagged->bHeap ? (Held_00000001412EB920*)(pTagged->nValue & ~1ull) : (Held_00000001412EB920*)pTagged;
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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A vector whose storage may be borrowed (the top bit of the capacity).
struct Vector_1412EB920
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    ~Vector_1412EB920()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_1412EB920
{
    char aPad00[0x10];
    Tagged14005F1C0 tTagged10;      // 0x10
    char aPad18[0x20];
    Tagged14005F1C0 tTagged38;      // 0x38
    char aPad40[0x20];
    Vector_1412EB920 tVector60;     // 0x60
    char aPad78[0x10];
    Vector_1412EB920 tVector88;     // 0x88
};

// Scalar deleting destructor: frees the two vectors (last first), destroys the two held callables (inline or
// on the heap) and resets their tagged slots, then frees the object when bit 0 of the flags is set.
// 0x00000001412EB920
Object_1412EB920* sub_00000001412EB920(Object_1412EB920* pObject, unsigned int nFlags)
{
    pObject->tVector88.~Vector_1412EB920();
    pObject->tVector60.~Vector_1412EB920();
    DestroyHeld(&pObject->tTagged38);
    DestroyHeld(&pObject->tTagged10);
    if (nFlags & 1)
        Release(pObject);
    return pObject;
}
