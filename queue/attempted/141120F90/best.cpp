// iblis: std:c++17
struct Target_1410F8740;
// Argument 3 is unused (LTCG drops its setup); what the caller passed there is not known.
void sub_000000014114D8B0(Target_1410F8740* pTarget, unsigned long long nId, void* pUnused, void* pData);   // 0x000000014114D8B0
struct Channel_1410F8740
{
    virtual Target_1410F8740* GetTarget();
};
struct Service_14123A930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Channel_1410F8740* GetChannel(int nChannel);   // 0x10
};
struct EventSinkHolder
{
    Service_14123A930* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Node_1411223D0;
struct Table_1411223D0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1411223D0** pBuckets;              // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Table_1411223D0() : nBucketCount(8), nSize(0), pBuckets(nullptr), fMaxLoadFactor(1.0f) {}
    void* operator new(unsigned long long nSize) { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Deleter_1411223D0
{
    void operator()(Table_1411223D0* pTable) const;   // 0x00000001411223D0
};

struct TablePtr_141120F90
{
    Table_1411223D0* p;
    Deleter_1411223D0 tDeleter;
    void reset(Table_1411223D0* pNew)
    {
        Table_1411223D0* pOld = p;
        p = pNew;
        if (pOld)
            tDeleter(pOld);
    }
};

struct Object_141120F90
{
    char aUnknown000[0x48];
    bool bReady;                            // 0x48
    char aUnknown049[0x230 - 0x49];
    TablePtr_141120F90 tTable;              // 0x230

    void Reset(int nChannelId);
};

static __forceinline void Notify_141120F90(int nChannelId, unsigned long long nId)
{
    if (Channel_1410F8740* pChannel = g_0000000141EBC5B8.pSink->GetChannel(nChannelId))
    {
        if (Target_1410F8740* pTarget = pChannel->GetTarget())
            sub_000000014114D8B0(pTarget, nId, pTarget, nullptr);
    }
}

// Sends the five reset notices to the channel's target and replaces the table with a new empty one.
// 0x0000000141120F90
void Object_141120F90::Reset(int nChannelId)
{
    auto& tTableRef = tTable;
    bReady = false;
    Notify_141120F90(nChannelId, 0x3fe5849e80000001ull);
    Notify_141120F90(nChannelId, 0x3fe5849e80000002ull);
    Notify_141120F90(nChannelId, 0x3fe5849e80000003ull);
    Notify_141120F90(nChannelId, 0x3fe5849e80000004ull);
    Notify_141120F90(nChannelId, 0x3fe5849e80000005ull);
    tTableRef.reset(new Table_1411223D0());
}
