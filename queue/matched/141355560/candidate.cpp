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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141723240[];   // 0x0000000141723240

struct Repeated_141355560
{
    void* pData;                        // 0x00
    void* pArena;                       // 0x08
    int nSize;                          // 0x10

    Repeated_141355560() : pData(0), pArena(0), nSize(0) {}
};

// A protobuf message with one repeated field.
struct Metadata_141355560
{
    void* p;
    Metadata_141355560() : p(0) {}
};

struct Msg_141355560
{
    const void* pVtbl;                  // 0x00
    Metadata_141355560 tMetadata;      // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    Repeated_141355560 tItems;          // 0x18
    void* pValue;                       // 0x30

    Msg_141355560() : pVtbl(g_0000000141723240)
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pValue = 0;
    }
};

struct Owner_141355560
{
    char unk0x00[0x30];
    unsigned aHasBits[1];               // 0x30
    char unk0x34[4];
    Msg_141355560* pChild;              // 0x38
};

// Marks the child field present and creates the child message on first use; returns it.
// 0x0000000141355560
Msg_141355560* sub_0000000141355560(Owner_141355560* pThis)
{
    pThis->aHasBits[0] |= 1;
    if (!pThis->pChild)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(Msg_141355560), 0x10);
        pThis->pChild = pMemory ? new (pMemory) Msg_141355560() : 0;
    }
    return pThis->pChild;
}
