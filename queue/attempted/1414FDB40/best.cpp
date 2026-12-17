struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141821B10[];   // 0x0000000141821B10

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct HolderTag_1414FDB40 {};
inline void* operator new(unsigned long long, void* pMemory, HolderTag_1414FDB40) noexcept { return pMemory; }

struct Holder_1414FDB40
{
    const void* pVtbl;              // 0x00
    String_140035890 tString;       // 0x08
    int nUnknown30;                 // 0x30
    int nUnknown34;                 // 0x34
    int nUnknown38;                 // 0x38
    int nUnknown3C;                 // 0x3C

    Holder_1414FDB40()
    {
        tString.nSize = 0;
        pVtbl = g_0000000141821B10;
        tString.nCapacity = 0x800000000000000F;
        tString.pData = tString.aBuffer;
        tString.pData[0] = 0;
        nUnknown34 = 0;
        nUnknown38 = 0;
        nUnknown3C = 0;
        nUnknown30 = 0;
    }
};

struct Owner_1414FDB40
{
    char pad00[0x30];
    unsigned int nFlags;            // 0x30
    char pad34[0x24];
    Holder_1414FDB40* pHolder;      // 0x58
};

// 0x1414FDB40
Holder_1414FDB40* sub_00000001414FDB40(Owner_1414FDB40* pOwner)
{
    pOwner->nFlags |= 0x10;
    if (pOwner->pHolder == nullptr)
    {
        pOwner->pHolder = new (GetAllocator()->Alloc(0x40, 0x10), HolderTag_1414FDB40()) Holder_1414FDB40();
    }
    return pOwner->pHolder;
}
