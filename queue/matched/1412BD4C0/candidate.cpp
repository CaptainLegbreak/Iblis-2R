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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001416684A0[];   // 0x00000001416684A0

struct Shared_1412BD4C0
{
    const void* pVtbl;      // 0x00
    void* p8;               // 0x08
    void* p10;              // 0x10
    int nRefs;              // 0x18
    bool b1C;               // 0x1C

    Shared_1412BD4C0() : pVtbl(g_00000001416684A0), p8(0), p10(0), nRefs(0), b1C(false) {}
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Handle_1412BD4C0
{
    Shared_1412BD4C0* pShared;
};

// 0x00000001412BD4C0
Handle_1412BD4C0* sub_00000001412BD4C0(Handle_1412BD4C0* pThis)
{
    pThis->pShared = 0;
    void* pMemory = GetAllocator()->Alloc(0x20, 0x10);
    Shared_1412BD4C0* pShared = pMemory ? new (pMemory) Shared_1412BD4C0() : 0;
    pThis->pShared = pShared;
    ++pShared->nRefs;
    return pThis;
}
