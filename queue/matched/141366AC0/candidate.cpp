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

struct sub_00000001413668C0_Msg;
sub_00000001413668C0_Msg* sub_00000001413668C0(sub_00000001413668C0_Msg* m);   // 0x00000001413668C0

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

// Allocates a 0x68 byte object through the default allocator and constructs it.
// 0x0000000141366AC0
void* sub_0000000141366AC0()
{
    void* pMemory = GetAllocator()->Alloc(0x68, 16);
    if (pMemory)
    {
        return ((void*)sub_00000001413668C0((sub_00000001413668C0_Msg*)pMemory));
    }

    return 0;
}
