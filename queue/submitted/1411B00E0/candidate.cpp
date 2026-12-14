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
extern const char g_00000001417CFBF0[];   // 0x00000001417CFBF0
void sub_0000000140713320();   // 0x0000000140713320

// A protobuf message with a string field, a pointer field and an int field that defaults to 10.
struct Msg_1411B00E0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pName;           // 0x18
    void* pValue;                           // 0x20
    int nCount;                             // 0x28

    Msg_1411B00E0() : pVtbl(g_00000001417CFBF0), pMetadata(0)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pName = pDefault;
        pValue = 0;
        nCount = 10;
    }
};

// Creates a new message with the default allocator; null when the allocation fails.
// 0x00000001411B00E0
Msg_1411B00E0* sub_00000001411B00E0()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_1411B00E0), 0x10);
    return pMemory ? new (pMemory) Msg_1411B00E0() : 0;
}
