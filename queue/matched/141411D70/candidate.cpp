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

// Installs the default allocator on first use (inlined into each caller).
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Object_141411D70;
Object_141411D70* sub_0000000141411B60(void* pMemory);   // 0x0000000141411B60

// Allocates a 0x58-byte object through the default allocator and constructs it.
// 0x0000000141411D70
Object_141411D70* sub_0000000141411D70()
{
    void* pMemory = GetAllocator()->Alloc(0x58, 0x10);
    if (pMemory != nullptr)
    {
        return sub_0000000141411B60(pMemory);
    }
    return nullptr;
}
