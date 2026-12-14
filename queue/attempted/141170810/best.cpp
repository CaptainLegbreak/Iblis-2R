struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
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

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

extern const char g_00000001417CBAB8[];   // 0x00000001417CBAB8

struct Child_0000000141170810
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int aFields[4];                         // 0x18

    Child_0000000141170810() : pVtbl(g_00000001417CBAB8)
    {
        pMetadata = 0;
        memset(&nCachedSize, 0, sizeof(nCachedSize) + sizeof(aFields));
        aHasBits[0] = 0;
    }
};

struct Message_0000000141170810
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x08];
    unsigned int nHasBits;                  // 0x10
    char _unk0x14[0x2C];
    Child_0000000141170810* pChild;         // 0x40

    Child_0000000141170810* MutableChild();
};

// Marks the child as set and creates it on first use.
// 0x0000000141170810
Child_0000000141170810* Message_0000000141170810::MutableChild()
{
    nHasBits |= 0x20;
    if (!pChild)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(Child_0000000141170810), 0x10);
        pChild = pMemory ? new (pMemory) Child_0000000141170810() : nullptr;
    }
    return pChild;
}
