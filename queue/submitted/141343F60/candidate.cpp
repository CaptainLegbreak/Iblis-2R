// Constructs a counted handle: allocates a fresh shared block, stores it and takes a reference.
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

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_00000001417555D0[];   // 0x00000001417555D0

struct Shared_141343F60
{
    const void* pVtbl;      // 0x00
    void* p8;               // 0x08
    void* p10;              // 0x10
    int nRefs;              // 0x18
    bool b1C;               // 0x1C

    Shared_141343F60() : pVtbl(g_00000001417555D0), p8(0), p10(0), nRefs(0), b1C(false) {}
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Handle_141343F60
{
    Shared_141343F60* pShared;
};

// 0x0000000141343F60
Handle_141343F60* sub_0000000141343F60(Handle_141343F60* pThis)
{
    pThis->pShared = 0;
    void* pMemory = GetAllocator()->Alloc(0x20, 0x10);
    Shared_141343F60* pShared = pMemory ? new (pMemory) Shared_141343F60() : 0;
    pThis->pShared = pShared;
    ++pShared->nRefs;
    return pThis;
}
