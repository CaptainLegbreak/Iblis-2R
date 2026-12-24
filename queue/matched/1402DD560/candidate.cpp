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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_0000000141645A58[];   // 0x0000000141645A58
extern const char g_0000000141645B18[];   // 0x0000000141645B18
extern const char g_00000001416459C8[];   // 0x00000001416459C8
extern const char g_0000000141645A60[];   // 0x0000000141645A60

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

struct VbTable_1402DD560
{
    int nSelf;
    int nVirtualBase;                              // +4: offset of the virtual base from the vbptr
};

// Stands for the compiler's scalar deleting destructor of a class with a virtual base reached through two bases:
// called with the second base's vfptr (0x18 bytes past the start of the object), it restores the vtables of the
// class and then of its base, frees the whole object through the default allocator when bit 0 of the flags is
// set, and returns the object.
// 0x00000001402DD560
void* sub_00000001402DD560(char* pThis, unsigned int nFlags)
{
    struct { char* v; } pObjectHeld;   // non-original: a one-member struct decides the register
    pObjectHeld.v = reinterpret_cast<char*>(reinterpret_cast<unsigned long long>(pThis) - 0x18);
    VbTable_1402DD560* pVbTable = *reinterpret_cast<VbTable_1402DD560**>(pThis - 0x18);
    *reinterpret_cast<const void**>(pThis + pVbTable->nVirtualBase - 0x18) = g_0000000141645A58;
    pVbTable = *reinterpret_cast<VbTable_1402DD560**>(pThis - 8);
    *reinterpret_cast<const void**>(pThis + pVbTable->nVirtualBase - 8) = g_0000000141645B18;
    pVbTable = *reinterpret_cast<VbTable_1402DD560**>(pThis - 0x18);
    *reinterpret_cast<const void**>(pThis + pVbTable->nVirtualBase - 0x18) = g_00000001416459C8;
    *reinterpret_cast<const void**>(pThis) = g_0000000141645A60;
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObjectHeld.v)
            pAllocator->Free(pObjectHeld.v);
    }
    return pObjectHeld.v;
}
