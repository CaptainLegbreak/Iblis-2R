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

extern const char g_0000000141805838[];   // 0x0000000141805838

struct Message_1413BEC50
{
    const void* pVTable;            // 0x00
    char* pData;                    // 0x08
    unsigned long long nCount;      // 0x10
    long long nCapacity;            // 0x18 (negative: storage not owned)
    char aInline[16];               // 0x20
    unsigned long long nHasBits;    // 0x30
    bool bFirst;                    // 0x38
    bool bSecond;                   // 0x39

    Message_1413BEC50()
        : pVTable(g_0000000141805838), pData(aInline), nCount(0), nCapacity((long long)0x800000000000000FULL)
    {
        *pData = 0;
        nHasBits = 0;
        bFirst = false;
        bSecond = false;
    }
};

// Creates the message in memory from the default allocator.
// 0x00000001413BEC50
Message_1413BEC50* sub_00000001413BEC50()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Message_1413BEC50), 0x10);
    return pMemory ? new (pMemory) Message_1413BEC50() : 0;
}
