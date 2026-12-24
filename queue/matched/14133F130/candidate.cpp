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

struct D2Message1413CD780Strc;
void* sub_000000014133EFB0(D2Message1413CD780Strc* pObject);   // 0x000000014133EFB0

// Allocates a 0x48-byte object from the engine allocator and constructs it.
// 0x000000014133F130
void* sub_000000014133F130()
{
    void* pMemory = GetAllocator()->Alloc(0x48, 0x10);
    if (pMemory)
        return sub_000000014133EFB0((D2Message1413CD780Strc*)pMemory);
    return nullptr;
}
