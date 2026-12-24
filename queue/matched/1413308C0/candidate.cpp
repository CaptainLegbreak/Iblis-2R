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

extern const char g_0000000141718938[];   // 0x0000000141718938

struct Message_1413308C0
{
    const void* pVTable;            // 0x00
    char* pData;                    // 0x08
    unsigned long long nCount;      // 0x10
    long long nCapacity;            // 0x18 (negative: storage not owned)
    char aInline[16];               // 0x20
    unsigned long long nHasBits;    // 0x30
    bool bFirst;                    // 0x38
    bool bSecond;                   // 0x39

    Message_1413308C0()
        : pVTable(g_0000000141718938), pData(aInline), nCount(0), nCapacity((long long)0x800000000000000FULL)
    {
        *pData = 0;
        nHasBits = 0;
        bFirst = false;
        bSecond = false;
    }
};

// Creates the message in memory from the default allocator.
// 0x00000001413308C0
Message_1413308C0* sub_00000001413308C0()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Message_1413308C0), 0x10);
    return pMemory ? new (pMemory) Message_1413308C0() : 0;
}
