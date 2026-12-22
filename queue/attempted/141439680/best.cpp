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

struct Produced_141439680
{
    virtual void Destroy(int nFlags);
};

struct Owned_141439680
{
    Produced_141439680* p;
    Owned_141439680() : p(nullptr) {}
    ~Owned_141439680()
    {
        if (p)
            p->Destroy(1);
    }
};

struct Source_141439680
{
    virtual void Slot0();
    virtual void Produce(Owned_141439680* pResult);   // +8
};

extern const char g_0000000141812EA8[];   // 0x0000000141812EA8

struct Wrapper_141439680
{
    const void* pVtbl;                      // 0x00
    Produced_141439680* pProduced;          // 0x08
    void* p10;                              // 0x10
    char* pName;                            // 0x18
    unsigned long long nNameSize;           // 0x20
    unsigned long long nNameCapacity;       // 0x28
    char szName[16];                        // 0x30
    unsigned long long nCount;              // 0x40
    void* aZero[14];                        // 0x48
};

struct Factory_141439680
{
    void* pVtbl;                            // 0x00
    Source_141439680* pSource;              // 0x08
    void* p10;                              // 0x10
};

struct Result_141439680
{
    Wrapper_141439680* p;
};

// 0x0000000141439680
Result_141439680* sub_0000000141439680(Factory_141439680* pFactory, Result_141439680* pResult)
{
    Source_141439680* pSource = pFactory->pSource;
    if (!pSource)
    {
        pResult->p = nullptr;
        return pResult;
    }
    Owned_141439680 tProduced;
    pSource->Produce(&tProduced);
    if (!tProduced.p)
    {
        pResult->p = nullptr;
        return pResult;
    }
    Wrapper_141439680* pWrapper = static_cast<Wrapper_141439680*>(GetAllocator()->Allocate(0xB8, 0x10));
    if (pWrapper)
    {
        pWrapper->pProduced = tProduced.p;
        tProduced.p = nullptr;
        pWrapper->p10 = pFactory->p10;
        pWrapper->pName = pWrapper->szName;
        pWrapper->nNameCapacity = 0x800000000000000Full;
        pWrapper->pVtbl = g_0000000141812EA8;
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
