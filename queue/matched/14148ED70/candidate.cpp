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

struct Object_14148ED70;
struct D2Message14151D090Strc;
void* sub_000000014148EA50(D2Message14151D090Strc* pObject);   // 0x000000014148EA50

// Allocates a 0x80-byte object through the default allocator and constructs it.
// 0x000000014148ED70
Object_14148ED70* sub_000000014148ED70()
{
    void* pMemory = GetAllocator()->Alloc(0x80, 0x10);
    if (pMemory != nullptr)
    {
        return ((Object_14148ED70*)sub_000000014148EA50((D2Message14151D090Strc*)pMemory));
    }
    return nullptr;
}
