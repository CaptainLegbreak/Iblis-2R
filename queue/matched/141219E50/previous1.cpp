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

extern const char g_00000001417DF1A8[];   // 0x00000001417DF1A8

struct Repeated_141219E50
{
    void* pElements;                    // 0x00
    long long nSizes;                   // 0x08 (size and capacity)
    int nTotal;                         // 0x10
    Repeated_141219E50() : pElements(0), nSizes(0), nTotal(0) {}
};

struct Message_141219E50
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    long long nHasBits;                 // 0x10
    Repeated_141219E50 tRepeated;       // 0x18
    void* p30;                          // 0x30
    void* p38;                          // 0x38

    Message_141219E50() : pVtbl(g_00000001417DF1A8), pMetadata(0)
    {
        nHasBits = 0;
        p30 = 0;
        p38 = 0;
    }
};

// 0x0000000141219E50
Message_141219E50* sub_0000000141219E50()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Message_141219E50), 0x10);
    return pMemory ? new (pMemory) Message_141219E50() : static_cast<Message_141219E50*>(pMemory);
}
