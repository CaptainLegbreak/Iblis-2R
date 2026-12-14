// Deleting destructor of a generated message with one owned sub-message; the default instance owns none.
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Owned_140712390
{
    virtual ~Owned_140712390();
};
extern Owned_140712390* g_0000000141DDCD10;   // 0x0000000141DDCD10

struct Owned_00000001407126D0
{
    virtual void Destroy(unsigned int nFlags);
};

struct Message_00000001407126D0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    char _unk0x10[0x20];
    Owned_00000001407126D0* pChild;         // 0x30
};

void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0
extern const char g_0000000141748A20[];   // 0x0000000141748A20
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// 0x00000001407126D0
Message_00000001407126D0* sub_00000001407126D0(Message_00000001407126D0* pThis, unsigned int nFlags)
{
    if (static_cast<void*>(pThis) == static_cast<void*>(g_0000000141DDCD10))
        pThis->pVtbl = g_0000000141748A20;
    else
    {
        pThis->pVtbl = g_0000000141748A20;
        if (pThis->pChild)
            pThis->pChild->Destroy(1);
    }
    sub_0000000140A7CCF0(&pThis->pMetadata);
    pThis->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
