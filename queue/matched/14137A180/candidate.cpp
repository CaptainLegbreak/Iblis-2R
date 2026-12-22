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

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_000000014137A180
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's inline destructor: destroys the held object (inline or on the heap), then resets the slot. Kept as a
// helper on the slot's address so the object pointer is not known non-null at the free below.
inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_000000014137A180* pHeld = pTagged->bHeap ? (Held_000000014137A180*)(pTagged->nValue & ~1ull) : (Held_000000014137A180*)pTagged;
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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A vector whose storage may be borrowed (the top bit of the capacity).
struct Vector_14137A180
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    ~Vector_14137A180()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_14137A180
{
    char aPad00[0x10];
    Tagged14005F1C0 tTagged10;      // 0x10
    char aPad18[0x20];
    Tagged14005F1C0 tTagged38;      // 0x38
    char aPad40[0x20];
    Vector_14137A180 tVector60;     // 0x60
    char aPad78[0x10];
    Vector_14137A180 tVector88;     // 0x88
};

// Scalar deleting destructor: frees the two vectors (last first), destroys the two held callables (inline or
// on the heap) and resets their tagged slots, then frees the object when bit 0 of the flags is set.
// 0x000000014137A180
Object_14137A180* sub_000000014137A180(Object_14137A180* pObject, unsigned int nFlags)
{
    pObject->tVector88.~Vector_14137A180();
    pObject->tVector60.~Vector_14137A180();
    DestroyHeld(&pObject->tTagged38);
    DestroyHeld(&pObject->tTagged10);
    if (nFlags & 1)
        Release(pObject);
    return pObject;
}
