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

struct Object_14081D670
{
    char aData[0x300];
    Object_14081D670(int nFlag, void* pArg0, void* pArg1);   // 0x000000014081D6F0
};

// 0x000000014081D670
Object_14081D670* sub_000000014081D670(void* pArg0, void* pArg1)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Object_14081D670), 0x10);
    Object_14081D670* pObject = 0;
    if (pMemory)
        pObject = new (pMemory) Object_14081D670(1, pArg0, pArg1);
    return pObject;
}
