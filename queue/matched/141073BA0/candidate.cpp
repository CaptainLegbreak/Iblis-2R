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
struct Object_000000014119FCF0;
void sub_000000014119FCF0(Object_000000014119FCF0* pThis);   // 0x000000014119FCF0

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_0000000141073BA0
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's inline destructor: destroys the held object (inline or on the heap), then resets the slot. Kept as a
// helper on the slot's address so the object pointer is not known non-null at the free below.
inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_0000000141073BA0* pHeld = pTagged->bHeap ? (Held_0000000141073BA0*)(pTagged->nValue & ~1ull) : (Held_0000000141073BA0*)pTagged;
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

struct Object_0000000141073BA0
{
    char aPad00[0x8];
    Tagged14005F1C0 tTagged;   // 0x8
    char aPad10[0x20];
    char aMember[8];   // 0x30
};

// Scalar deleting destructor: destroys the member, destroys the held object (inline or on the heap) and resets its tagged
// slot, then frees the object when bit 0 of the flags is set.
// 0x0000000141073BA0
Object_0000000141073BA0* sub_0000000141073BA0(Object_0000000141073BA0* pObject, unsigned int nFlags)
{
    sub_000000014119FCF0((Object_000000014119FCF0*)pObject->aMember);
    DestroyHeld(&pObject->tTagged);
    if (nFlags & 1)
        Release(pObject);
    return pObject;
}

