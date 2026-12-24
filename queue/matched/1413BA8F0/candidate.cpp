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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

void sub_00000001413BA960(char* pBase);   // 0x00000001413BA960

// Scalar deleting destructor reached through the base at 8: destroys the member at 0x50 of the base, then frees
// the whole object when bit 0 of the flags is set. Returns the object.
// 0x00000001413BA8F0
char* sub_00000001413BA8F0(char* pBase, unsigned int nFlags)
{
    sub_00000001413BA960(pBase + 0x50);
    if (nFlags & 1)
    {
        char* pObject = pBase - 8;
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pBase - 8;
}
