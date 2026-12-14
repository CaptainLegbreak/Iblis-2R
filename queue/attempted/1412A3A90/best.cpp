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
extern void* g_00000001417F0E00[];   // 0x00000001417F0E00
void sub_0000000140713320();   // 0x0000000140713320

struct Message_1412A3A90
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned long long nHasBits;        // 0x10
    ProtoString_1413B9650* pA;          // 0x18
    ProtoString_1413B9650* pB;          // 0x20
    int nCachedSize;                    // 0x28
    char pad2C[0x4];

    Message_1412A3A90()
    {
        pVtbl = g_00000001417F0E00;
        pMetadata = 0;
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nHasBits = 0;
        pA = pEmpty;
        pB = pEmpty;
        nCachedSize = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }


// Allocates and constructs a new message (New()).
// 0x00000001412A3A90
Message_1412A3A90* sub_00000001412A3A90()
{
    return new (GetAllocator()->Allocate(sizeof(Message_1412A3A90), 0x10)) Message_1412A3A90;
}
