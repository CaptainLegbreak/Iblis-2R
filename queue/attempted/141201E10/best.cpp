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

extern const char g_00000001417DC480[];   // 0x00000001417DC480

struct sub_0000000141201E10_Object
{
    const void* pVtbl;   // 0x00
    void* p08;
    void* p10;
    void* p18;
    void* p20;
    void* p28;

    sub_0000000141201E10_Object()
        : pVtbl(g_00000001417DC480), p08(0), p10(0), p18(0), p20(0), p28(0)
    {
    }
};

// Creates the object in memory from the default allocator (a factory's create).
// 0x0000000141201E10
sub_0000000141201E10_Object* sub_0000000141201E10()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(sub_0000000141201E10_Object), 0x10);
    return pMemory ? new (pMemory) sub_0000000141201E10_Object() : 0;
}
