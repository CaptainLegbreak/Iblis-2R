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
extern char g_00000001418064A0[];   // 0x00000001418064A0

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

struct String_1413C4E90
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set while the inline buffer is used
    char aInline[16];           // 0x18

    __forceinline String_1413C4E90()
    {
        nSize = 0;
        nCapacity = 0x800000000000000F;
        pData = aInline;
        aInline[0] = 0;
    }
};

// A generated message holding one string and two cleared fields.
struct Message_1413C4E90
{
    const void* pVtbl;          // 0x00
    String_1413C4E90 tText;           // 0x08
    unsigned long long n30;     // 0x30
    unsigned long long n38;     // 0x38
    unsigned long long n40;     // 0x40
    unsigned long long n48;     // 0x48
    unsigned long long n50;     // 0x50

    Message_1413C4E90()
    {
        pVtbl = g_00000001418064A0;
        n30 = 0;
        n38 = 0;
        n40 = 0;
        n48 = 0;
        n50 = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Owner_1413C4E90
{
    char pad00[0x30];
    unsigned int nHasBits;   // 0x30
    char pad34[0x58 - 0x34];
    Message_1413C4E90* pMessage;   // 0x58
};

// Marks has-bit 0x20 and returns the owner's message at +0x58, creating it on the default allocator the first time.
// 0x00000001413C4E90
Message_1413C4E90* sub_00000001413C4E90(Owner_1413C4E90* pOwner)
{
    pOwner->nHasBits |= 0x20;
    if (!pOwner->pMessage)
    {
        Message_1413C4E90* pNew = static_cast<Message_1413C4E90*>(GetAllocator()->Allocate(0x58, 0x10));
        if (pNew)
            new (pNew) Message_1413C4E90;
        pOwner->pMessage = pNew;
    }
    return pOwner->pMessage;
}
