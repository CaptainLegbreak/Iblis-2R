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

struct D2Message141420F10Strc;
void* sub_00000001413920F0(D2Message141420F10Strc* pObject);   // 0x00000001413920F0

// Allocates a 0x48-byte object with 0x10 alignment from the global allocator and constructs it.
// 0x0000000141392270
void* sub_0000000141392270()
{
    void* pObject = GetAllocator()->Alloc(0x48, 0x10);
    if (pObject)
        return sub_00000001413920F0((D2Message141420F10Strc*)pObject);
    return nullptr;
}
