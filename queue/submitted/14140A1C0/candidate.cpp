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

extern const char g_000000014180BC38[];   // 0x000000014180BC38

struct sub_000000014140A1C0Obj
{
    const void* pVTable;            // 0x00
    char* pData;                    // 0x08
    unsigned long long nCount;      // 0x10
    long long nCapacity;            // 0x18 (negative: storage not owned)
    char aInline[16];               // 0x20
    void* p30;                      // 0x30
    void* p38;                      // 0x38
    void* p40;                      // 0x40

    sub_000000014140A1C0Obj()
        : pVTable(g_000000014180BC38), pData(aInline), nCount(0), nCapacity((long long)0x800000000000000FULL)
    {
        *pData = 0;
        p30 = 0;
        p38 = 0;
        p40 = 0;
    }
};

// Creates the object in memory from the default allocator (a factory's create).
// 0x000000014140A1C0
sub_000000014140A1C0Obj* sub_000000014140A1C0()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(sub_000000014140A1C0Obj), 0x10);
    return pMemory ? new (pMemory) sub_000000014140A1C0Obj() : 0;
}
