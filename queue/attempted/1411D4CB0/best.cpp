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

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417D4D30[];   // 0x00000001417D4D30
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320

// A repeated field: storage pointer, size and capacity (its constructor zeroes them).
struct Repeated_1411D4CB0
{
    void* pData;                        // 0x00
    long long nSize;                    // 0x08
    int nCapacity;                      // 0x10

    Repeated_1411D4CB0() : pData(0), nSize(0), nCapacity(0) {}
};

// A protobuf message with a string, two pointers, a repeated field and one more value.
struct Msg_00000001411D4CB0
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    void* p18;                          // 0x18
    ProtoString_1413B9650* pName;       // 0x20
    void* p28;                          // 0x28
    Repeated_1411D4CB0 tItems;          // 0x30
    long long n48;                      // 0x48
    Msg_00000001411D4CB0() : pVtbl(g_00000001417D4D30), pMetadata(0)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pName = pEmpty;
        p18 = 0;
        p28 = 0;
        n48 = 0;
    }
};
// Creates the message in memory from the default allocator (its factory's create).
// 0x00000001411D4CB0
Msg_00000001411D4CB0* sub_00000001411D4CB0()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_00000001411D4CB0), 0x10);
    return pMemory ? new (pMemory) Msg_00000001411D4CB0() : 0;
}
