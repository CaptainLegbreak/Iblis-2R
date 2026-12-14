typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
extern "C" void* memset(void*, int, unsigned long long);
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

extern const char g_00000001417A68D0[];   // 0x00000001417A68D0

struct Object_140D79990
{
    Object_140D79990()
    {
        pVtbl = g_00000001417A68D0;
        q08 = 0;
        q28 = 0;
        q30 = 0;
        d38 = 0;
        q10 = 0;
        q18 = 0;
        q20 = 0;
        q40 = 0;
        q48 = 0;
        q50 = 0;
        q58 = 0;
    }

    const void* pVtbl;                      // 0x00
    unsigned long long q08;                 // 0x08
    unsigned long long q10;                 // 0x10
    unsigned long long q18;                 // 0x18
    unsigned long long q20;                 // 0x20
    unsigned long long q28;                 // 0x28
    unsigned long long q30;                 // 0x30
    int d38;                                // 0x38
    unsigned long long q40;                 // 0x40
    unsigned long long q48;                 // 0x48
    unsigned long long q50;                 // 0x50
    unsigned long long q58;                 // 0x58
};

// Allocates and constructs an empty object (0x60 bytes, 16-aligned).
// 0x0000000140D79990
Object_140D79990* sub_0000000140D79990()
{
    void* pMemory = GetAllocator()->Allocate(0x60, 0x10);
    return pMemory ? new (pMemory) Object_140D79990() : 0;
}
