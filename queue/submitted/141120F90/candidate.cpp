// iblis: std:c++17
struct Target_1410F8740;
// Argument 3 is unused (LTCG drops its setup); what the caller passed there is not known.
void sub_000000014114D8B0(Target_1410F8740* pTarget, unsigned long long nId, void* pUnused, void* pData);   // 0x000000014114D8B0

struct Channel_1410F8740
{
    virtual Target_1410F8740* GetTarget();
};

struct Reply_14123A930;
struct Service_14123A930
{
    virtual void Slot0(); virtual void Slot1();
    virtual Channel_1410F8740* GetChannel(int nChannel);              // slot 2
    virtual void Slot3(); virtual void Slot4();
    virtual void Request(int nFirst, int nSecond, int nKind, void* pData, Reply_14123A930* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_14123A930* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

inline void Notify_141120F90(int nChannel, unsigned long long nId)
{
    if (Channel_1410F8740* pChannel = g_0000000141EBC5B8.pSink->GetChannel(nChannel))
    {
        if (Target_1410F8740* pTarget = pChannel->GetTarget())
            sub_000000014114D8B0(pTarget, nId, pTarget, nullptr);
    }
}

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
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

struct Table_1411223D0
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Table_1411223D0() { nBuckets = 8; nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f; }
    static void* operator new(unsigned long long nBytes) noexcept { return GetAllocator()->Allocate(nBytes, 0x10); }
};
struct Deleter_1411223D0
{
    void operator()(Table_1411223D0* pTable) const;   // 0x00000001411223D0
};

// Owns the table; replacing it deletes the old one.
struct TablePtr_141120F90 : Deleter_1411223D0
{
    Table_1411223D0* p;

    void Reset(Table_1411223D0* pNew)
    {
        Table_1411223D0* pOld = p;
        p = pNew;
        if (pOld)
            (*this)(pOld);
    }
};

struct Owner_141120F90
{
    char aUnknown00[0x48];
    bool bReady;                            // 0x48
    char aUnknown49[0x230 - 0x49];
    TablePtr_141120F90 tTable;               // 0x230

    void sub_0000000141120F90(int nChannel);
};

// Takes back the five whisper callbacks from the channel with this id and starts over with an empty table.
// 0x0000000141120F90
void Owner_141120F90::sub_0000000141120F90(int nChannel)
{
    bReady = false;
    Notify_141120F90(nChannel, 0x3FE5849E80000001ull);
    Notify_141120F90(nChannel, 0x3FE5849E80000002ull);
    Notify_141120F90(nChannel, 0x3FE5849E80000003ull);
    Notify_141120F90(nChannel, 0x3FE5849E80000004ull);
    Notify_141120F90(nChannel, 0x3FE5849E80000005ull);
    tTable.Reset(new Table_1411223D0);
}
