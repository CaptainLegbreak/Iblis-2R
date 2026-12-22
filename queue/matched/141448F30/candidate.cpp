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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

void sub_0000000141448FA0(char* pBase);   // 0x0000000141448FA0

// Scalar deleting destructor reached through the base at 8: destroys the member at 0x50 of the base, then frees
// the whole object when bit 0 of the flags is set. Returns the object.
// 0x0000000141448F30
char* sub_0000000141448F30(char* pBase, unsigned int nFlags)
{
    sub_0000000141448FA0(pBase + 0x50);
    if (nFlags & 1)
    {
        char* pObject = pBase - 8;
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pBase - 8;
}
