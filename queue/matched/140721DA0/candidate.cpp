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
extern char g_000000014174E620[];   // 0x000000014174E620

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
void sub_0000000140713320();   // 0x0000000140713320
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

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


struct UnknownFieldSet_140721DA0
{
    void* pFields;
    UnknownFieldSet_140721DA0() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x38 bytes.
struct Message_140721DA0
{
    const void* pVtbl;                          // 0x00
    UnknownFieldSet_140721DA0 tUnknownFields;   // 0x08
    unsigned int aHasBits[1];                   // 0x10
    int nCachedSize;                            // 0x14
    ProtoString_1413B9650* p18;                 // 0x18
    ProtoString_1413B9650* p20;                 // 0x20
    ProtoString_1413B9650* p28;                 // 0x28
    bool b30;                                   // 0x30
    bool b31;                                   // 0x31

    Message_140721DA0()
        : pVtbl(g_000000014174E620)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = pEmpty;
        p20 = pEmpty;
        p28 = pEmpty;
        b30 = false;
        b31 = false;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_140721DA0
{
    char unk0x00[0x10];
    unsigned int nHasBits;                  // 0x10
    char unk0x14[0x3C];
    Message_140721DA0* pChild;              // 0x50
};

// Mutable accessor: marks the field present and creates the child message on the default allocator when missing.
// 0x0000000140721DA0
Message_140721DA0* sub_0000000140721DA0(Owner_140721DA0* pOwner)
{
    pOwner->nHasBits |= 0x20;
    if (!pOwner->pChild)
        pOwner->pChild = new Message_140721DA0;
    return pOwner->pChild;
}
