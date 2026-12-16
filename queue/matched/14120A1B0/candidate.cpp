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
extern const char g_00000001417388B0[];   // 0x00000001417388B0

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_000000014120A1B0
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's inline destructor: destroys the held object (inline or on the heap), then resets the slot. Kept as a
// helper on the slot's address so the object pointer is not known non-null at the free below.
inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_000000014120A1B0* pHeld = pTagged->bHeap ? (Held_000000014120A1B0*)(pTagged->nValue & ~1ull) : (Held_000000014120A1B0*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(pTagged);
    }
}

struct Object_000000014120A1B0
{
    const void* pVtbl;            // 0x00
    Tagged14005F1C0 tTagged08;    // 0x08
    char aPad10[0x20];
    Tagged14005F1C0 tTagged30;    // 0x30
};

// Scalar deleting destructor: destroys the objects held in the two tagged slots (inline or on the heap) and resets the
// slots, restores the base class's vtable, then frees the object when bit 0 of the flags is set.
// 0x000000014120A1B0
Object_000000014120A1B0* sub_000000014120A1B0(Object_000000014120A1B0* pObject, unsigned int nFlags)
{
    DestroyHeld(&pObject->tTagged30);
    DestroyHeld(&pObject->tTagged08);
    pObject->pVtbl = g_00000001417388B0;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
