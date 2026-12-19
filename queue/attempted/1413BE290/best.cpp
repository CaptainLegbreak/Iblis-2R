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
extern char g_0000000141805838[];   // 0x0000000141805838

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

struct String_1413BE290
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set while the inline buffer is used
    char aInline[16];           // 0x18

    __forceinline String_1413BE290()
    {
    }
};

// A generated message holding one string and two cleared fields.
struct Message_1413BE290
{
    const void* pVtbl;          // 0x00
    String_1413BE290 tText;           // 0x08
    unsigned long long n30;     // 0x30
    bool b38;                   // 0x38
    bool b39;                   // 0x39
    char pad3A[6];

    Message_1413BE290()
    {
        tText.nSize = 0;
        pVtbl = g_0000000141805838;
        tText.nCapacity = 0x800000000000000F;
        tText.pData = tText.aInline;
        tText.aInline[0] = 0;
        n30 = 0;
        b38 = false;
        b39 = false;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Owner_1413BE290
{
    char pad00[0x30];
    unsigned int nHasBits;   // 0x30
    char pad34[0x38 - 0x34];
    Message_1413BE290* pMessage;   // 0x38
};

// Marks has-bit 0x1 and returns the owner's message at +0x38, creating it on the default allocator the first time.
// 0x00000001413BE290
Message_1413BE290* sub_00000001413BE290(Owner_1413BE290* pOwner)
{
    pOwner->nHasBits |= 0x1;
    if (!pOwner->pMessage)
    {
        pOwner->pMessage = new (GetAllocator()->Allocate(0x40, 0x10)) Message_1413BE290;
    }
    return pOwner->pMessage;
}
