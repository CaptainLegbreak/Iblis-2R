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

extern const char g_00000001417CE928[];   // 0x00000001417CE928

struct Repeated_140C60BF0
{
    void* pData;                        // 0x00
    void* pArena;                       // 0x08
    int nSize;                          // 0x10

    Repeated_140C60BF0() : pData(0), pArena(0), nSize(0) {}
};

// A protobuf message with one repeated field.
struct Metadata_140C60BF0
{
    void* p;
    Metadata_140C60BF0() : p(0) {}
};

struct Msg_140C60BF0
{
    const void* pVtbl;                  // 0x00
    Metadata_140C60BF0 tMetadata;      // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    void* pValue;                       // 0x18
    Repeated_140C60BF0 tItems;          // 0x20

    Msg_140C60BF0() : pVtbl(g_00000001417CE928)
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pValue = 0;
    }
};

struct Owner_140C60BF0
{
    char unk0x00[0x10];
    unsigned aHasBits[1];               // 0x10
    char unk0x14[0x2C];
    Msg_140C60BF0* pChild;              // 0x40
};

// Marks the child field present and creates the child message on first use; returns it.
// 0x0000000140C60BF0
Msg_140C60BF0* sub_0000000140C60BF0(Owner_140C60BF0* pThis)
{
    pThis->aHasBits[0] |= 0x10;
    if (!pThis->pChild)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(Msg_140C60BF0), 0x10);
        pThis->pChild = pMemory ? new (pMemory) Msg_140C60BF0() : 0;
    }
    return pThis->pChild;
}
