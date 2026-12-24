// iblis: std:c++17
struct Target_1410743A0;
// Argument 3 is unused (LTCG drops its setup); what the caller passed there is not known.
void sub_00000001410C9270(Target_1410743A0* pTarget, unsigned long long nId, void* pUnused, void* pData);   // 0x00000001410C9270

struct Channel_1410743A0
{
    virtual Target_1410743A0* GetTarget();
};

struct Reply_1411B60C0;
struct Service_1411B60C0
{
    virtual void Slot0(); virtual void Slot1();
    virtual Channel_1410743A0* GetChannel(int nChannel);              // slot 2
    virtual void Slot3(); virtual void Slot4();
    virtual void Request(int nFirst, int nSecond, int nKind, void* pData, Reply_1411B60C0* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_1411B60C0* pSink;
};
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8

inline void Notify_14109C860(int nChannel, unsigned long long nId)
{
    if (Channel_1410743A0* pChannel = g_0000000141DCD1E8.pSink->GetChannel(nChannel))
    {
        if (Target_1410743A0* pTarget = pChannel->GetTarget())
            sub_00000001410C9270(pTarget, nId, pTarget, nullptr);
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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Table_14109DCA0
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Table_14109DCA0() { nBuckets = 8; nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f; }
    static void* operator new(unsigned long long nBytes) noexcept { return GetAllocator()->Allocate(nBytes, 0x10); }
};
struct Deleter_14109DCA0
{
    void operator()(Table_14109DCA0* pTable) const;   // 0x000000014109DCA0
};

// Owns the table; replacing it deletes the old one.
struct TablePtr_14109C860 : Deleter_14109DCA0
{
    Table_14109DCA0* p;

    void Reset(Table_14109DCA0* pNew)
    {
        Table_14109DCA0* pOld = p;
        p = pNew;
        if (pOld)
            (*this)(pOld);
    }
};

struct Owner_14109C860
{
    char aUnknown00[0x48];
    bool bReady;                            // 0x48
    char aUnknown49[0x230 - 0x49];
    TablePtr_14109C860 tTable;               // 0x230

    void sub_000000014109C860(int nChannel);
};

// Takes back the five whisper callbacks from the channel with this id and starts over with an empty table.
// 0x000000014109C860
void Owner_14109C860::sub_000000014109C860(int nChannel)
{
    bReady = false;
    Notify_14109C860(nChannel, 0x3FE5849E80000001ull);
    Notify_14109C860(nChannel, 0x3FE5849E80000002ull);
    Notify_14109C860(nChannel, 0x3FE5849E80000003ull);
    Notify_14109C860(nChannel, 0x3FE5849E80000004ull);
    Notify_14109C860(nChannel, 0x3FE5849E80000005ull);
    tTable.Reset(new Table_14109DCA0);
}
