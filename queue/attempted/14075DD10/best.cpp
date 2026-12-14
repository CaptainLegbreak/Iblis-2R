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

extern const char g_00000001417528D0[];   // 0x00000001417528D0

struct Object_14075DD10
{
    const void* pVtbl;                  // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    int n20;                            // 0x20
    bool b24;                           // 0x24

    Object_14075DD10() : pVtbl(g_00000001417528D0), p08(0), p10(0), p18(0), n20(0), b24(false)
    {
    }
};

// Creates the object in memory from the default allocator.
// 0x000000014075DD10
Object_14075DD10* sub_000000014075DD10()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Object_14075DD10), 0x10);
    return pMemory ? new (pMemory) Object_14075DD10() : 0;
}
