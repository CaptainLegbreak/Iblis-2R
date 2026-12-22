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

// 0x0000000140BB4B20
void* sub_0000000140BB4B20(void* pUnused, void* pMemory, size_t nSize)
{
    IAllocator* pAllocator = GetAllocator();
    if (!pMemory)
    {
        return nullptr;
    }
    return pAllocator->Realloc(pMemory, nSize + 0x10);
}
