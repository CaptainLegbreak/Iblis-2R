struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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
extern const char g_00000001417320B8[];   // 0x00000001417320B8
extern const char g_0000000141732110[];   // 0x0000000141732110
extern const char g_0000000141732030[];   // 0x0000000141732030
extern const char g_00000001417320E0[];   // 0x00000001417320E0

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct VbTable_140326A50
{
    int nSelf;
    int nVirtualBase;                              // +4: offset of the virtual base from the vbptr
};

// Stands for the compiler's scalar deleting destructor of a class with a virtual base reached through two bases:
// called with the second base's vfptr (0x18 bytes past the start of the object), it restores the vtables of the
// class and then of its base, frees the whole object through the default allocator when bit 0 of the flags is
// set, and returns the object.
// 0x0000000140326A50
void* sub_0000000140326A50(char* pThis, unsigned int nFlags)
{
    struct { char* v; } pObjectHeld;   // non-original: a one-member struct decides the register
    pObjectHeld.v = reinterpret_cast<char*>(reinterpret_cast<unsigned long long>(pThis) - 0x18);
    VbTable_140326A50* pVbTable = *reinterpret_cast<VbTable_140326A50**>(pThis - 0x18);
    *reinterpret_cast<const void**>(pThis + pVbTable->nVirtualBase - 0x18) = g_00000001417320B8;
    pVbTable = *reinterpret_cast<VbTable_140326A50**>(pThis - 8);
    *reinterpret_cast<const void**>(pThis + pVbTable->nVirtualBase - 8) = g_0000000141732110;
    pVbTable = *reinterpret_cast<VbTable_140326A50**>(pThis - 0x18);
    *reinterpret_cast<const void**>(pThis + pVbTable->nVirtualBase - 0x18) = g_0000000141732030;
    *reinterpret_cast<const void**>(pThis) = g_00000001417320E0;
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObjectHeld.v)
            pAllocator->Free(pObjectHeld.v);
    }
    return pObjectHeld.v;
}
