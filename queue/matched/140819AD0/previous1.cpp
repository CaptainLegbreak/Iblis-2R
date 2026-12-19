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
extern void* g_0000000141758478[];   // 0x0000000141758478
void sub_0000000140713320();   // 0x0000000140713320

// A protobuf message with two string fields, an int and two bools.
struct Msg_140819AD0
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    int n18;                            // 0x18
    bool b1C;                           // 0x1C
    bool b1D;                           // 0x1D
    ProtoString_1413B9650* pString20;   // 0x20
    ProtoString_1413B9650* pString28;   // 0x28

    Msg_140819AD0() : pVtbl(g_0000000141758478), pMetadata(0)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pString20 = pEmpty;
        pString28 = pEmpty;
        n18 = 0;
        b1C = false;
        b1D = false;
    }
};

// Creates a new message with the default allocator.
// 0x0000000140819AD0
Msg_140819AD0* sub_0000000140819AD0()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_140819AD0), 0x10);
    Msg_140819AD0* pMsg = 0;
    if (pMemory)
        pMsg = new (pMemory) Msg_140819AD0();
    return pMsg;
}
