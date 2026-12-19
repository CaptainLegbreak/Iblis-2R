// Ported by tools/clone_port.py from the verified 0x00000001412A2300 (sub_00000001412A2300): the same code once relocations are masked.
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
extern void* g_00000001417CE740[];   // 0x00000001417CE740
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
void sub_0000000140713320();   // 0x0000000140713320
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// A protobuf message with one string field and two pointer fields.
struct Msg_1412A2300
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    void* p18;                          // 0x18
    ProtoString_1413B9650* pString;     // 0x20
    void* p28;                          // 0x28

    Msg_1412A2300() : pVtbl(g_00000001417CE740), pMetadata(0)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pString = pEmpty;
        p18 = 0;
        p28 = 0;
    }
};

// Creates a new message with the default allocator.
// 0x00000001411A9690
Msg_1412A2300* sub_00000001411A9690()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_1412A2300), 0x10);
    return pMemory ? new (pMemory) Msg_1412A2300() : 0;
}
