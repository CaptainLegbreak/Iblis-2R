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

extern void* g_00000001417E06F0[];   // 0x00000001417E06F0

// A protobuf message with two repeated fields and two scalars.
struct Msg_00000001412207C0
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned long long nBits;           // 0x10
    void* p18;                          // 0x18
    void* p20;
    void* p28;
    int n30;
    void* p38;
    void* p40;
    void* p48;
    void* p50;
    int n58;
    void* p60;                          // 0x60
    Msg_00000001412207C0()
    {
        pVtbl = g_00000001417E06F0;
        pMetadata = 0;
        p20 = 0; p28 = 0; n30 = 0;
        p38 = 0; p40 = 0; p48 = 0; p50 = 0; n58 = 0;
        nBits = 0; p18 = 0; p60 = 0;
    }
};

// Creates the message in memory from the default allocator (its factory's create).
// 0x00000001412207C0
Msg_00000001412207C0* sub_00000001412207C0()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_00000001412207C0), 0x10);
    return pMemory ? new (pMemory) Msg_00000001412207C0() : 0;
}
