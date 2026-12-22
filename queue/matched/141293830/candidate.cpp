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

extern const char g_00000001417EF188[];   // 0x00000001417EF188
struct ProtoString_1413B9650;
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320

// A repeated field: element storage plus its counts.
struct Repeated_141293830
{
    void* pFirst;                       // 0x00
    void* pSecond;                      // 0x08

    Repeated_141293830() : pFirst(0), pSecond(0) {}
};

// The cached serialized size.
struct CachedSize_141293830
{
    int nSize;

    CachedSize_141293830() : nSize(0) {}
};

// A protobuf message with two scalar fields and one repeated field.
struct Msg_141293830
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned long long nFirst;          // 0x10
    unsigned long long volatile nSecond; // 0x18
    Repeated_141293830 tRepeated;       // 0x20
    CachedSize_141293830 tCachedSize;   // 0x30

    Msg_141293830() : pVtbl(g_00000001417EF188), pMetadata(0)
    {
        sub_0000000140713320();
        nFirst = 0;
        nSecond = 0;
    }
};

// Creates a new message with the default allocator.
// 0x0000000141293830
Msg_141293830* sub_0000000141293830()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_141293830), 0x10);
    return pMemory ? new (pMemory) Msg_141293830() : 0;
}
