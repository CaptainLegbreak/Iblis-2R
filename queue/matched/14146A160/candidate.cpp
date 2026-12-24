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

void sub_0000000141469F90(void* pMember);   // 0x0000000141469F90

// Scalar deleting destructor (compiler-made in the original): entered through the base at +0x90: runs the
// object's destructor body, then frees the object when asked to.
// 0x000000014146A160
void* sub_000000014146A160(void* pBase, unsigned int nFlags)
{
    pBase = reinterpret_cast<char*>(pBase) - 0x90;
    sub_0000000141469F90(pBase);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pBase)
            pAllocator->Free(pBase);
    }
    return pBase;
}
