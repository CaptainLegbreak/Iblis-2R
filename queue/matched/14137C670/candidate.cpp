struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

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

struct D2Message14140B300Strc;
void* sub_000000014137C4E0(D2Message14140B300Strc* pObject);   // 0x000000014137C4E0

// Allocates a 0x50-byte object (16-byte aligned) and constructs it.
// 0x000000014137C670
void* sub_000000014137C670()
{
    void* pMemory = GetAllocator()->Alloc(0x50, 0x10);
    if (pMemory)
        return sub_000000014137C4E0((D2Message14140B300Strc*)pMemory);
    return nullptr;
}
