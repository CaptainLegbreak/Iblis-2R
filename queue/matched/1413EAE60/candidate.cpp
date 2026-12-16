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

extern const char g_0000000141808588[];   // 0x0000000141808588

struct Message_1413EAE60
{
    const void* pVTable;            // 0x00
    char* pData;                    // 0x08
    unsigned long long nCount;      // 0x10
    long long nCapacity;            // 0x18 (negative: storage not owned)
    char aInline[16];               // 0x20
    unsigned long long nHasBits;    // 0x30
    void* p38;                      // 0x38
    void** ppItems;                 // 0x40
    int nItems;                     // 0x48

    Message_1413EAE60()
        : pVTable(g_0000000141808588), pData(aInline), nCount(0), nCapacity((long long)0x800000000000000FULL)
    {
        *pData = 0;
        p38 = 0;
        ppItems = 0;
        nItems = 0;
        nHasBits = 0;
    }
};

// Creates the message in memory from the default allocator.
// 0x00000001413EAE60
Message_1413EAE60* sub_00000001413EAE60()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Message_1413EAE60), 0x10);
    return pMemory ? new (pMemory) Message_1413EAE60() : 0;
}
