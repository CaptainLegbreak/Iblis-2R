struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Object_14081D5F0
{
    Object_14081D5F0(int nReserved, void* pFirst, void* pSecond);   // 0x000000014081D6F0
    char aData[0x300];
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// 0x000000014081D5F0
Object_14081D5F0* sub_000000014081D5F0(void* pFirst, void* pSecond)
{
    Object_14081D5F0* pObject = nullptr;
    void* pMemory = GetAllocator()->Allocate(0x300, 0x10);
    if (pMemory)
        pObject = new (pMemory) Object_14081D5F0(0, pFirst, pSecond);
    return pObject;
}
