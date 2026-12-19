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
extern char g_00000001418216C8[];   // 0x0000000141805838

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

struct String_1415261A0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set while the inline buffer is used
    char aInline[16];           // 0x18

    __forceinline String_1415261A0()
    {
        nSize = 0;
        nCapacity = 0x800000000000000F;
        pData = aInline;
        aInline[0] = 0;
    }
};

// A generated message holding one string and two cleared fields.
#pragma pack(push, 4)
struct Message_1415261A0
{
    const void* pVtbl;          // 0x00
    String_1415261A0 tText;           // 0x08
    int nCachedSize;            // 0x30
    unsigned long long n34;     // 0x34
    unsigned long long n3C;     // 0x3C
    int n44;                    // 0x44

    Message_1415261A0()
    {
        pVtbl = g_00000001418216C8;
        n34 = 0;
        n3C = 0;
        n44 = 0;
        nCachedSize = 0;
    }
};

#pragma pack(pop)

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Owner_1415261A0
{
    char pad00[0x30];
    unsigned int nHasBits;   // 0x30
    char pad34[0x78 - 0x34];
    Message_1415261A0* pMessage;   // 0x78
};

// Marks has-bit 0x400 and returns the owner's message at +0x78, creating it on the default allocator the first time.
// 0x00000001415261A0
Message_1415261A0* sub_00000001415261A0(Owner_1415261A0* pOwner)
{
    pOwner->nHasBits |= 0x400;
    if (!pOwner->pMessage)
    {
        pOwner->pMessage = new (GetAllocator()->Allocate(0x48, 0x10)) Message_1415261A0;
    }
    return pOwner->pMessage;
}
