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

struct Object_14148D950;
struct D2Message14151BDD0Strc;
void* sub_000000014148D790(D2Message14151BDD0Strc* pObject);   // 0x000000014148D790

// Allocates a 0x48-byte object through the default allocator and constructs it.
// 0x000000014148D950
Object_14148D950* sub_000000014148D950()
{
    void* pMemory = GetAllocator()->Alloc(0x48, 0x10);
    if (pMemory != nullptr)
    {
        return ((Object_14148D950*)sub_000000014148D790((D2Message14151BDD0Strc*)pMemory));
    }
    return nullptr;
}
