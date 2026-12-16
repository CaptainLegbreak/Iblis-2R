typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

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

extern const char g_00000001417EB9D8[];   // 0x00000001417EB9D8

// A repeated field: data, arena, size.
struct Repeated_141276B60
{
    void* pData;                        // 0x00
    void* pArena;                       // 0x08
    int nSize;                          // 0x10

    Repeated_141276B60() : pData(0), pArena(0), nSize(0) {}
};

// A pair of pointers cleared on construction.
struct Pair_141276B60
{
    void* pFirst;                       // 0x00
    void* pSecond;                      // 0x08

    Pair_141276B60() : pFirst(0), pSecond(0) {}
};

// A protobuf message with one pointer pair and three repeated fields.
struct Msg_141276B60
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    Pair_141276B60 tPair;               // 0x18
    int nUnset28;                       // 0x28, not set by the constructor
    Repeated_141276B60 tFirst;          // 0x30
    Repeated_141276B60 tSecond;         // 0x48
    Repeated_141276B60 tThird;          // 0x60

    Msg_141276B60() : pVtbl(g_00000001417EB9D8), pMetadata(0)
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};

// Creates a new message with the default allocator; null when the allocation fails.
// 0x0000000141276B60
Msg_141276B60* sub_0000000141276B60()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_141276B60), 0x10);
    return pMemory ? new (pMemory) Msg_141276B60() : 0;
}
