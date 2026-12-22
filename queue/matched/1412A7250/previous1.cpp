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
extern void* g_00000001417F1B20[];   // 0x00000001417F1B20
// iblis: differs legacy source spelling; ABI-identical to the verified type
void sub_0000000140713320();   // 0x0000000140713320
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// A protobuf message with three string fields and one pointer field.
struct Msg_1412A7250
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    ProtoString_1413B9650* pFirst;      // 0x18
    ProtoString_1413B9650* pSecond;     // 0x20
    ProtoString_1413B9650* pThird;      // 0x28
    void* p30;                          // 0x30

    Msg_1412A7250() : pVtbl(g_00000001417F1B20), pMetadata(0)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pFirst = pEmpty;
        pSecond = pEmpty;
        pThird = pEmpty;
        p30 = 0;
    }
};

// Creates a new message with the default allocator.
// 0x00000001412A7250
Msg_1412A7250* sub_00000001412A7250()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_1412A7250), 0x10);
    return pMemory ? new (pMemory) Msg_1412A7250() : 0;
}
