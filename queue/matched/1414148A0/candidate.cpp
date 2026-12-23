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

// Installs the default allocator on first use (inlined into each caller).
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Message_1414146F0;
Message_1414146F0* sub_00000001414146F0(Message_1414146F0* pObject);   // 0x00000001414146F0

// Allocates a 0x68-byte object through the default allocator and constructs it.
// 0x00000001414148A0
Message_1414146F0* sub_00000001414148A0()
{
    void* pMemory = GetAllocator()->Alloc(0x68, 0x10);
    if (pMemory != nullptr)
    {
        return sub_00000001414146F0((Message_1414146F0*)pMemory);
    }
    return nullptr;
}
