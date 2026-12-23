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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_00000001417EE230[];   // 0x00000001417EE230
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320

// A protobuf message with one string field.
struct Msg_000000014128C840
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    ProtoString_1413B9650* pName;       // 0x18
    ProtoString_1413B9650* pValue;      // 0x20
    ProtoString_1413B9650* pExtra;      // 0x28

    Msg_000000014128C840() : pVtbl((const char*)g_00000001417EE230), pMetadata(0)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pName = pEmpty;
        pValue = pEmpty;
        pExtra = pEmpty;
    }
};

// Creates the message in memory from the default allocator (its factory's create).
// 0x000000014128C840
Msg_000000014128C840* sub_000000014128C840()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_000000014128C840), 0x10);
    return pMemory ? new (pMemory) Msg_000000014128C840() : 0;
}
