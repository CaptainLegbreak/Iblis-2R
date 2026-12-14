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

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_000000014174DAD8[];   // 0x000000014174DAD8
void sub_0000000140713320();   // 0x0000000140713320

struct Message_140738400
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned long long nHasBits;        // 0x10
    ProtoString_1413B9650* pA;          // 0x18
    ProtoString_1413B9650* pB;          // 0x20
    long long nValue;                   // 0x28

    Message_140738400() : pVtbl(g_000000014174DAD8), pMetadata(0)
    {
        sub_0000000140713320();
        nHasBits = 0;
        pA = g_0000000141DEAF58;
        pB = g_0000000141DEAF58;
        nValue = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }


// Allocates and constructs a new message (New()).
// 0x0000000140738400
Message_140738400* sub_0000000140738400()
{
    return new (GetAllocator()->Allocate(sizeof(Message_140738400), 0x10)) Message_140738400;
}
