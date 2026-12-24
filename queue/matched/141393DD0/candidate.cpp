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

struct D2Message1414229D0Strc;
void* sub_0000000141393BB0(D2Message1414229D0Strc* pObject);   // 0x0000000141393BB0

// Allocates a 0x88-byte object with 0x10 alignment from the global allocator and constructs it.
// 0x0000000141393DD0
void* sub_0000000141393DD0()
{
    void* pObject = GetAllocator()->Alloc(0x88, 0x10);
    if (pObject)
        return sub_0000000141393BB0((D2Message1414229D0Strc*)pObject);
    return nullptr;
}
