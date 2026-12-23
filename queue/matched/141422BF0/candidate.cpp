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

struct D2Message1414229D0Strc;
void* sub_00000001414229D0(D2Message1414229D0Strc* pObject);   // 0x00000001414229D0

// Allocates a 0x88-byte object with 0x10 alignment from the global allocator and constructs it.
// 0x0000000141422BF0
void* sub_0000000141422BF0()
{
    void* pObject = GetAllocator()->Alloc(0x88, 0x10);
    if (pObject)
        return sub_00000001414229D0((D2Message1414229D0Strc*)pObject);
    return nullptr;
}
