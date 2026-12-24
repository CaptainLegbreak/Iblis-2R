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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Message_14139B940;
Message_14139B940* sub_000000014139B940(Message_14139B940* pThis);   // 0x000000014139B940

// Allocates a 0x78-byte object from the engine allocator and constructs it.
// 0x000000014139BD10
void* sub_000000014139BD10()
{
    void* pMemory = GetAllocator()->Alloc(0x78, 0x10);
    if (pMemory)
        return ((void*)sub_000000014139B940((Message_14139B940*)pMemory));
    return nullptr;
}
