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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
void sub_0000000141386530(void* a0);   // 0x0000000141386530
struct Owner_000000014131F210;
void sub_000000014131F210(Owner_000000014131F210* pThis);   // 0x000000014131F210
extern const char g_0000000141800DC0[];   // 0x0000000141800DC0
extern const char g_0000000141800DA8[];   // 0x0000000141800DA8
extern const char g_000000014171B3F0[];   // 0x000000014171B3F0

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_0000000141385AE0
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's inline destructor: destroys the held object (inline or on the heap), then resets the slot. Kept as a
// helper on the slot's address so the object pointer is not known non-null at the free below.
inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_0000000141385AE0* pHeld = pTagged->bHeap ? (Held_0000000141385AE0*)(pTagged->nValue & ~1ull) : (Held_0000000141385AE0*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(pTagged);
    }
}

struct Object_0000000141385AE0
{
    const void* pVtbl;          // 0x00
    const void* pSecondVtbl;    // 0x08
    char aPad10[0x20];
    char aMember30[0x10];       // 0x30
    Tagged14005F1C0 tTagged;    // 0x40
};

// Scalar deleting destructor of a message with two bases: sets both vtables, clears the fields, destroys the held object
// (inline or on the heap) and resets its tagged slot, destroys the member, restores the second base's vtable, then frees
// the object when bit 0 of the flags is set.
// 0x0000000141385AE0
Object_0000000141385AE0* sub_0000000141385AE0(Object_0000000141385AE0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141800DC0;
    pObject->pSecondVtbl = g_0000000141800DA8;
    sub_0000000141386530(pObject);
    DestroyHeld(&pObject->tTagged);
    sub_000000014131F210((Owner_000000014131F210*)pObject->aMember30);
    pObject->pSecondVtbl = g_000000014171B3F0;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
