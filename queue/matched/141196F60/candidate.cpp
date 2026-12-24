struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Held_141196F60
{
    virtual void Destroy(unsigned int nFlags) = 0;
};
union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
extern const char g_000000014164BCD0[];   // 0x000000014164BCD0

// A tagged slot: the held object inline, or its address with bit 0 set (0x14005EF70's type).
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

inline Held_141196F60* GetHeld(Tagged14005F1C0* pSlot)
{
    if (pSlot->bHeap)
        return reinterpret_cast<Held_141196F60*>(pSlot->nValue & ~1ull);
    return reinterpret_cast<Held_141196F60*>(pSlot);
}

struct Object_141196F60
{
    const void* pVtbl;                      // 0x00
    char pad08[8];
    Tagged14005F1C0 tSlot;                   // 0x10
};

// Scalar deleting destructor (compiler-made in the original): destroys the held object (inline at +0x10, or on the
// heap when bit 0 of the slot is set) and resets the slot, then frees the object when bit 0 of the flags is set.
// 0x0000000141196F60
Object_141196F60* sub_0000000141196F60(Object_141196F60* pObject, unsigned int nFlags)
{
    Held_141196F60* pHeld = GetHeld(&pObject->tSlot);
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(&pObject->tSlot);
    }
    pObject->pVtbl = g_000000014164BCD0;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
