typedef unsigned long long size_t;

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* Realloc(void* pMemory, size_t nSize);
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

// 0x0000000140B3ABB0
void* sub_0000000140B3ABB0(void* pUnused, void* pMemory, size_t nSize)
{
    IAllocator* pAllocator = GetAllocator();
    if (!pMemory)
    {
        return nullptr;
    }
    return pAllocator->Realloc(pMemory, nSize + 0x10);
}
