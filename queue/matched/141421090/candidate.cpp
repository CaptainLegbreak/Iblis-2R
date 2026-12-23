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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct D2Message141420F10Strc;
void* sub_0000000141420F10(D2Message141420F10Strc* pObject);   // 0x0000000141420F10

// Allocates a 0x48-byte object with 0x10 alignment from the global allocator and constructs it.
// 0x0000000141421090
void* sub_0000000141421090()
{
    void* pObject = GetAllocator()->Alloc(0x48, 0x10);
    if (pObject)
        return sub_0000000141420F10((D2Message141420F10Strc*)pObject);
    return nullptr;
}
