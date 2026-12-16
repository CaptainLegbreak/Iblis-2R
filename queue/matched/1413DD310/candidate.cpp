typedef unsigned long long size_t;
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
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

extern const char g_0000000141807050[];   // 0x0000000141807050

struct sub_00000001413DD310Obj
{
    const void* pVTable;            // 0x00
    char* pData;                    // 0x08
    unsigned long long nCount;      // 0x10
    long long nCapacity;            // 0x18 (negative: storage not owned)
    char aInline[16];               // 0x20
    unsigned aHasBits[1];           // 0x30
    int nCachedSize;                // 0x34
    int n38;                        // 0x38

    sub_00000001413DD310Obj()
        : pVTable(g_0000000141807050), pData(aInline), nCount(0), nCapacity((long long)0x800000000000000FULL)
    {
        *pData = 0;
        nCachedSize = 0;
        n38 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};

// A protobuf-style message (inline-buffer string, has-bits, cached size, one int).
// Creates the object in memory from the default allocator (a factory's create).
// 0x00000001413DD310
sub_00000001413DD310Obj* sub_00000001413DD310()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(sub_00000001413DD310Obj), 0x10);
    return pMemory ? new (pMemory) sub_00000001413DD310Obj() : 0;
}
