// Allocates a 0x50-byte object through the default allocator and constructs it, or returns null when the allocation fails.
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

void* sub_00000001413D1CE0(void* pMemory);   // 0x00000001413D1CE0

// Installs the default allocator on first use (inlined into each caller).
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// 0x00000001413D1C80
void* sub_00000001413D1C80()
{
    void* pMemory = GetAllocator()->Alloc(0x50, 16);
    if (pMemory)
    {
        return sub_00000001413D1CE0(pMemory);
    }
    return 0;
}
