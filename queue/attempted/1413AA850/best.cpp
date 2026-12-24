// Creates a wrapper object around what the source (+8) produces (its vtable +8): null when there is no source or it
// produced nothing; otherwise a 0xB8-byte object that takes ownership of it, keeps the owner's +0x10 value, an
// empty name and a count of 1.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

struct Produced_1413AA850
{
    virtual void Destroy(int nFlags);
};

struct Owned_1413AA850
{
    Produced_1413AA850* p;
    Owned_1413AA850() : p(nullptr) {}
    ~Owned_1413AA850()
    {
        if (p)
            p->Destroy(1);
    }
};

struct Source_1413AA850
{
    virtual void Slot0();
    virtual void Produce(Owned_1413AA850* pResult);   // +8
};

extern const char g_0000000141725FD8[];   // 0x0000000141725FD8

struct Wrapper_1413AA850
{
    const void* pVtbl;                      // 0x00
    Produced_1413AA850* pProduced;          // 0x08
    void* p10;                              // 0x10
    char* pName;                            // 0x18
    unsigned long long nNameSize;           // 0x20
    unsigned long long nNameCapacity;       // 0x28
    char szName[16];                        // 0x30
    unsigned long long nCount;              // 0x40
    void* aZero[14];                        // 0x48
};

struct Factory_1413AA850
{
    void* pVtbl;                            // 0x00
    Source_1413AA850* pSource;              // 0x08
    void* p10;                              // 0x10
};

struct Result_1413AA850
{
    Wrapper_1413AA850* p;
};

// 0x00000001413AA850
Result_1413AA850* sub_00000001413AA850(Factory_1413AA850* pFactory, Result_1413AA850* pResult)
{
    Source_1413AA850* pSource = pFactory->pSource;
    if (!pSource)
    {
        pResult->p = nullptr;
        return pResult;
    }
    Owned_1413AA850 tProduced;
    pSource->Produce(&tProduced);
    if (!tProduced.p)
    {
        pResult->p = nullptr;
        return pResult;
    }
    Wrapper_1413AA850* pWrapper = static_cast<Wrapper_1413AA850*>(GetAllocator()->Allocate(0xB8, 0x10));
    if (pWrapper)
    {
        pWrapper->pProduced = tProduced.p;
        tProduced.p = nullptr;
        pWrapper->p10 = pFactory->p10;
        pWrapper->pName = pWrapper->szName;
        pWrapper->nNameCapacity = 0x800000000000000Full;
        pWrapper->pVtbl = g_0000000141725FD8;
        pWrapper->nNameSize = 0;
        pWrapper->pName[0] = 0;
        for (int i = 0; i < 4; ++i)
            pWrapper->aZero[i] = nullptr;
        pWrapper->nCount = 1;
        for (int i = 4; i < 14; ++i)
            pWrapper->aZero[i] = nullptr;
    }
    pResult->p = pWrapper;
    return pResult;
}
