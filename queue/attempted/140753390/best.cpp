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
extern void* g_0000000141751010[];   // 0x00000001417E1380
void sub_0000000140713320();   // 0x0000000140713320

// A protobuf message with one string field, one 64-bit field, a 16-bit field and a bool.
struct Msg_140753390
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    ProtoString_1413B9650* pString;     // 0x18
    long long n20;                      // 0x20
    short n28;                          // 0x28
    bool b2A;                           // 0x2A

    Msg_140753390() : pVtbl(g_0000000141751010), pMetadata(0)
    {
        sub_0000000140713320();
        nCachedSize = 0; pString = g_0000000141DEAF58; n20 = 0; n28 = 0; b2A = false; memset(aHasBits, 0, sizeof(aHasBits));
    }
};

// Creates a new message with the default allocator.
// 0x0000000140753390
Msg_140753390* sub_0000000140753390()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_140753390), 0x10);
    return pMemory ? new (pMemory) Msg_140753390() : 0;
}
