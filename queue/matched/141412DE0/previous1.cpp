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

extern const char g_000000014180C7A8[];   // 0x000000014180C7A8

struct InlineString16
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];

    InlineString16()
        : pData(aInline), nSize(0), nCapacity(15 | 0x8000000000000000ull)
    {
        pData[0] = 0;
    }
};

struct Object_0000000141412DE0
{
    const void* pVtbl;                      // 0x00
    InlineString16 tName;                   // 0x08
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48

    Object_0000000141412DE0() : pVtbl(g_000000014180C7A8)
    {
        p30 = 0;
        p38 = 0;
        p40 = 0;
        p48 = 0;
    }
};

// Creates the object in memory from the default allocator (its factory's create).
// 0x0000000141412DE0
Object_0000000141412DE0* sub_0000000141412DE0()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Object_0000000141412DE0), 0x10);
    return pMemory ? new (pMemory) Object_0000000141412DE0() : 0;
}
