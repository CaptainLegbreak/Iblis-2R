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

struct sub_0000000140A98FA0_Object;
sub_0000000140A98FA0_Object* sub_0000000140A98FA0(void* pMemory);   // 0x0000000140A98FA0

// 0x0000000140A99190
sub_0000000140A98FA0_Object* sub_0000000140A99190()
{
    void* pMemory = GetAllocator()->Alloc(0xB8, 0x10);
    if (pMemory)
        return sub_0000000140A98FA0(pMemory);
    return nullptr;
}
