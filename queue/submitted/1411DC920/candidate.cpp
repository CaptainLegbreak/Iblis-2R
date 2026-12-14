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

extern const char g_00000001417CE4C0[];   // 0x00000001417CE4C0

// A protobuf message with five pointer-sized fields.
struct Msg_1411DC920
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    void* p18;                          // 0x18
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30

    Msg_1411DC920() : pVtbl(g_00000001417CE4C0), pMetadata(0)
    {
        nCachedSize = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        p30 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};

struct Owner_1411DC920
{
    unsigned char pad00[0x10];
    unsigned aHasBits[1];               // 0x10
    unsigned char pad14[0x14];
    Msg_1411DC920* pMessage;            // 0x28
};

// mutable_ accessor: marks the field present and creates the message on first use.
// 0x00000001411DC920
Msg_1411DC920* sub_00000001411DC920(Owner_1411DC920* pOwner)
{
    pOwner->aHasBits[0] |= 0x4;
    if (!pOwner->pMessage)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(Msg_1411DC920), 0x10);
        pOwner->pMessage = pMemory ? new (pMemory) Msg_1411DC920() : 0;
    }
    return pOwner->pMessage;
}
