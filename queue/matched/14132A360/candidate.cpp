// Allocates a 0x90-byte object through the default allocator and constructs it, or returns null when the allocation fails.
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

struct Message_14132A080;
void* sub_000000014132A080(Message_14132A080* pObject);   // 0x000000014132A080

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

// 0x000000014132A360
void* sub_000000014132A360()
{
    void* pMemory = GetAllocator()->Alloc(0x90, 16);
    if (pMemory)
    {
        return sub_000000014132A080((Message_14132A080*)pMemory);
    }
    return 0;
}
