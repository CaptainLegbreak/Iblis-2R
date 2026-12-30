// iblis: std:c++17
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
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
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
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
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0c

    __forceinline void ReleaseWeak()
    {
        volatile long* const pn = &nWeaks;
        long nLeft = _InterlockedExchangeAdd(pn, -1);
        if (nLeft - 1 == 0)
            DeleteThis();
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            ReleaseWeak();
        }
    }
};
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern void* g_0000000141734E58[];   // 0x0000000141734E58
extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
struct Owner_14146F510;
struct Message_14146F510;
Message_14146F510* sub_000000014146F510(Owner_14146F510* pThis);   // 0x000000014146F510

// The unknown fields, kept as a string with a 16-byte inline buffer.
struct LiteString_1412D59C0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[16];                           // 0x18

    __forceinline LiteString_1412D59C0() : nSize(0) { pData = aBuffer; nCapacity = 0x800000000000000full; *pData = 0; }

    __forceinline ~LiteString_1412D59C0()
    {
        if ((long long)nCapacity >= 0)
        {
            char* const p = pData;
            reinterpret_cast<IAllocator*>(sub_0000000140B3AC60())->Free(p);
        }
    }
};
struct Message_000000014149E2C0
{
    void MergeFrom(const Message_000000014149E2C0& from);   // 0x000000014149E2C0
};
struct MessageTable
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};
// How much of the telemetry is sent: a kind and a rate.
struct Sampling_14149E2C0
{
    const void* pVtbl;                          // 0x00
    LiteString_1412D59C0 tUnknownFields;        // 0x08
    unsigned int aHasBits[1];                   // 0x30
    int nCachedSize;                            // 0x34
    int nKind;                                  // 0x38
    float fRate;                                // 0x3c

    __forceinline Sampling_14149E2C0() : pVtbl(g_0000000141734E58) { SharedCtor(); }
    __forceinline Sampling_14149E2C0(const Sampling_14149E2C0& from) : pVtbl(g_0000000141734E58)
    {
        SharedCtor();
        MergeFrom(from);
    }
    __forceinline ~Sampling_14149E2C0() { pVtbl = g_0000000141734E58; }
    __forceinline void SharedCtor()
    {
        nCachedSize = 0;
        nKind = 0;
        fRate = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    __forceinline void MergeFrom(const Sampling_14149E2C0& from) { reinterpret_cast<Message_000000014149E2C0*>(this)->MergeFrom(reinterpret_cast<const Message_000000014149E2C0&>(from)); }
    __forceinline void Clear() { reinterpret_cast<MessageTable*>(this)->Clear(); }
    __forceinline void CopyFrom(const Sampling_14149E2C0& from)
    {
        if (&from == this)
            return;
        Clear();
        MergeFrom(from);
    }
    __forceinline void set_kind(int n) { aHasBits[0] |= 1; nKind = n; }
    __forceinline void set_rate(float f) { aHasBits[0] |= 2; fRate = f; }
};
struct Counts
{
    const void* pVtbl;                          // 0x00
    long nUses;                                 // 0x08
    long nWeaks;                                // 0x0c

    __forceinline Counts() { nUses = 1; nWeaks = 1; pVtbl = g_0000000141645AF8; }
};
// The make_shared control block: counts, then the object in place.
struct SamplingBlock : Counts
{
    Sampling_14149E2C0 tObject;                 // 0x10

    __forceinline SamplingBlock(const Sampling_14149E2C0& t) : Counts(), tObject(t) {}
};
struct Shared_14146FD20
{
    Sampling_14149E2C0* pObject;                // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline void Reset(SamplingBlock* pBlock)
    {
        IRefCount* const pOld = pRep;
        pObject = &pBlock->tObject;
        pRep = reinterpret_cast<IRefCount*>(pBlock);
        if (pOld)
            pOld->Release();
    }
};
__forceinline int KindOf(int n)
{
    int r = 0;
    if (n == 0)
        r = 0;
    else if (n == 1)
        r = 1;
    return r;
}
struct Service_14146FD20
{
    char a00[0xD8];
    Shared_14146FD20 tSampling;                 // 0xd8
    char aE8[8];
    Owner_14146F510* pOptions;                  // 0xf0

    void sub_000000014146FD20(int nKind, float fRate);
};

// Takes a new sampling and puts it into the options in use.
// 0x000000014146FD20
void Service_14146FD20::sub_000000014146FD20(int nKind, float fRate)
{
    {
        Sampling_14149E2C0 t;
        t.set_kind(KindOf(nKind));
        t.set_rate(fRate);
        tSampling.Reset(new (GetAllocator()->Allocate(sizeof(SamplingBlock), 0x10)) SamplingBlock(t));
    }
    if (pOptions)
        reinterpret_cast<Sampling_14149E2C0*>(sub_000000014146F510(pOptions))->CopyFrom(*tSampling.pObject);
}
