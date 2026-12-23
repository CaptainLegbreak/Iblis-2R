// Allocates a 0x58-byte object through the default allocator and constructs it, or returns null when the allocation fails.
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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

struct sub_00000001412BF700_Msg;
sub_00000001412BF700_Msg* sub_00000001412BF700(sub_00000001412BF700_Msg* m);   // 0x00000001412BF700

// Installs the default allocator on first use (inlined into each caller).
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// 0x00000001412BF9F0
void* sub_00000001412BF9F0()
{
    void* pMemory = GetAllocator()->Alloc(0x58, 16);
    if (pMemory)
    {
        return ((void*)sub_00000001412BF700((sub_00000001412BF700_Msg*)pMemory));
    }
    return 0;
}
