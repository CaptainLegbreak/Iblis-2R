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

extern const char g_00000001417CAD18[];   // 0x00000001417CAD18

// A protobuf message with two int fields, the second defaulting to 1.
struct Msg_141170B30
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    int n18;                            // 0x18
    int n1C;                            // 0x1C

    Msg_141170B30()
    {
        pMetadata = 0;
        pVtbl = g_00000001417CAD18;
        memset(aHasBits, 0, sizeof(aHasBits));
        nCachedSize = 0;
        n18 = 0;
        n1C = 1;
    }
};

struct Owner_141170B30
{
    unsigned char pad00[0x10];
    unsigned aHasBits[1];               // 0x10
    unsigned char pad14[0x0C];
    Msg_141170B30* pMessage;            // 0x20
};

// mutable_ accessor: marks the field present and creates the message on first use.
// 0x0000000141170B30
Msg_141170B30* sub_0000000141170B30(Owner_141170B30* pOwner)
{
    pOwner->aHasBits[0] |= 0x2;
    if (!pOwner->pMessage)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(Msg_141170B30), 0x10);
        pOwner->pMessage = pMemory ? new (pMemory) Msg_141170B30() : 0;
    }
    return pOwner->pMessage;
}
