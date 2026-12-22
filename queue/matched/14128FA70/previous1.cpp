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
extern const char g_00000001417EEF28[];   // 0x00000001417EEF28
void sub_0000000140713320();   // 0x0000000140713320

// A protobuf message with a string, an enum (default 1) and three bools.
struct Msg_000000014128FA70
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    int nEnum;                          // 0x18
    bool bFirst;                        // 0x1C
    bool bSecond;                       // 0x1D
    bool bThird;                        // 0x1E
    ProtoString_1413B9650* pName;       // 0x20

    Msg_000000014128FA70() : pVtbl(g_00000001417EEF28), pMetadata(0)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        pName = pEmpty;
        nEnum = 1;
        bFirst = false;
        bSecond = false;
        bThird = false;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};

// Creates the message in memory from the default allocator (its factory's create).
// 0x000000014128FA70
Msg_000000014128FA70* sub_000000014128FA70()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_000000014128FA70), 0x10);
    return pMemory ? new (pMemory) Msg_000000014128FA70() : 0;
}
