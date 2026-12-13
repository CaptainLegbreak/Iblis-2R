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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

void* sub_0000000141419640(void* pObject);   // 0x0000000141419640

// Allocates a 0x50-byte object with 0x10 alignment from the global allocator and constructs it.
// 0x0000000141419880
void* sub_0000000141419880()
{
    void* pObject = GetAllocator()->Alloc(0x50, 0x10);
    if (pObject)
        return sub_0000000141419640(pObject);
    return nullptr;
}
