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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Object_1407AC4D0
{
    Object_1407AC4D0(int nReserved, void* pFirst, void* pSecond, void* pUnused);   // 0x00000001407AC5D0
    char aData[0x300];
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// 0x00000001407AC4D0
Object_1407AC4D0* sub_00000001407AC4D0(void* pFirst, void* pSecond)
{
    Object_1407AC4D0* pObject = nullptr;
    void* pMemory = GetAllocator()->Allocate(0x300, 0x10);
    if (pMemory)
        pObject = new (pMemory) Object_1407AC4D0(0, pFirst, pSecond, nullptr);
    return pObject;
}
