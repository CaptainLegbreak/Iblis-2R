typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

struct Object_1407AC550
{
    char aData[0x300];
    Object_1407AC550(int nFlag, void* pArg0, void* pArg1, void* pUnused);   // 0x00000001407AC5D0
};

// 0x00000001407AC550
Object_1407AC550* sub_00000001407AC550(void* pArg0, void* pArg1)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Object_1407AC550), 0x10);
    Object_1407AC550* pObject = 0;
    if (pMemory)
        pObject = new (pMemory) Object_1407AC550(1, pArg0, pArg1, nullptr);
    return pObject;
}
