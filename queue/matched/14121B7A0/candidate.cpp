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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Held_14121B7A0
{
    virtual void Destroy(unsigned int nFlags) = 0;
};
union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
extern const char g_00000001417388B0[];   // 0x00000001417388B0

// A tagged slot: the held object inline, or its address with bit 0 set (0x14005F1C0's type).
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

inline Held_14121B7A0* GetHeld(Tagged14005F1C0* pSlot)
{
    if (pSlot->bHeap)
        return reinterpret_cast<Held_14121B7A0*>(pSlot->nValue & ~1ull);
    return reinterpret_cast<Held_14121B7A0*>(pSlot);
}

struct Object_14121B7A0
{
    const void* pVtbl;                      // 0x00
    char pad08[8];
    Tagged14005F1C0 tSlot;                   // 0x10
};

// Scalar deleting destructor (compiler-made in the original): destroys the held object (inline at +0x10, or on the
// heap when bit 0 of the slot is set) and resets the slot, then frees the object when bit 0 of the flags is set.
// 0x000000014121B7A0
Object_14121B7A0* sub_000000014121B7A0(Object_14121B7A0* pObject, unsigned int nFlags)
{
    Held_14121B7A0* pHeld = GetHeld(&pObject->tSlot);
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(&pObject->tSlot);
    }
    pObject->pVtbl = g_00000001417388B0;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
