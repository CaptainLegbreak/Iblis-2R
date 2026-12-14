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

extern const char g_00000001417528D0[];   // 0x00000001417528D0

// A small protobuf message (0x28 bytes).
struct Msg_000000014075D3C0
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    long long n18;                      // 0x18
    int n20;                            // 0x20
    bool b24;                           // 0x24

    Msg_000000014075D3C0()
    {
        pMetadata = 0;
        pVtbl = g_00000001417528D0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        memset(&n18, 0, reinterpret_cast<char*>(&b24) - reinterpret_cast<char*>(&n18) + sizeof(b24));
    }
};

struct Owner_000000014075D3C0
{
    char pad00[0x10];
    unsigned aHasBits[1];               // 0x10
    char pad14[0x50 - 0x14];
    Msg_000000014075D3C0* pValue;       // 0x50
};

// The mutable getter of the message field at 0x50: marks it present and makes it on first use.
// 0x000000014075D3C0
Msg_000000014075D3C0* sub_000000014075D3C0(Owner_000000014075D3C0* pThis)
{
    pThis->aHasBits[0] |= 0x80;
    if (!pThis->pValue)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(Msg_000000014075D3C0), 0x10);
        pThis->pValue = pMemory ? new (pMemory) Msg_000000014075D3C0() : 0;
    }
    return pThis->pValue;
}
