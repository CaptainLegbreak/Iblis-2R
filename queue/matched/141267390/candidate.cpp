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

struct Msg_141267130;
Msg_141267130* sub_0000000141267130(Msg_141267130* m);   // 0x0000000141267130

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

// Allocates a 0x60 byte object through the default allocator and constructs it.
// 0x0000000141267390
void* sub_0000000141267390()
{
    void* pMemory = GetAllocator()->Alloc(0x60, 16);
    if (pMemory)
    {
        return ((void*)sub_0000000141267130((Msg_141267130*)pMemory));
    }

    return 0;
}
