// iblis: std:c++17
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);           // +0x20
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
__forceinline unsigned long long Length(const char* sz) { return *sz ? strlen(sz) : 0; }
// The string library's search from the end for one of several characters.
static __forceinline unsigned long long FindLastOf(const char* pText, unsigned long long nSize, const char* pSet, unsigned long long nPos, unsigned long long nCount)
{
    if (nPos > nSize)
        nPos = nSize;
    if (!nCount)
        return nPos;
    if (!nSize)
        return ~0ull;
    unsigned long long n = nSize - 1;
    if (nPos < n)
        n = nPos;
    for (;;)
    {
        for (unsigned long long i = 0; i < nCount; ++i)
            if (pText[n] == pSet[i])
                return n;
        if (!n)
            break;
        --n;
    }
    return ~0ull;
}
struct ProtoString_14132B2C0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline ProtoString_14132B2C0() : nSize(0)
    {
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
    __forceinline ~ProtoString_14132B2C0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
    ProtoString_14132B2C0(const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    ProtoString_14132B2C0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    ProtoString_14132B2C0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    __forceinline char* end() { return pData + nSize; }
    __forceinline void push_back(char c)
    {
        const unsigned long long nNew = nSize + 1;
        reserve(nNew);
        *end() = c;
        pData[nNew] = 0;
        nSize = nNew;
    }
};

__forceinline unsigned long long RFind(const ProtoString_14132B2C0& t, char c, unsigned long long nPos = ~0ull) { return FindLastOf(t.pData, t.nSize, &c, nPos, 1); }

#pragma intrinsic(_InterlockedIncrement)
extern "C" long _InterlockedIncrement(volatile long* pn);
extern "C" long _InterlockedExchangeAdd(volatile long* pn, long n);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Message_0000000141489AA0;
unsigned long long sub_0000000141463B90(const ProtoString_14132B2C0& tName, const ProtoString_14132B2C0& tVersion, const Message_0000000141489AA0& tContext);   // 0x0000000141463B90

struct IRefCount
{
    virtual void Slot0();
    volatile long nUses;                        // 0x08
    volatile long nWeaks;                       // 0x0c

    __forceinline void AddWeak()
    {
        _InterlockedExchangeAdd(&nWeaks, 1);
    }
};
struct Clock_14146B900
{
    virtual void Slot0();
    virtual long long* Now(long long* pn);
};
template <class T> struct Shared;
template <class T> struct Weak
{
    T* pObject;                                 // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline Weak(const Shared<T>& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            pRep->AddWeak();
    }
};
template <class T> struct Shared
{
    T* pObject;                                 // 0x00
    IRefCount* pRep;                            // 0x08

};
struct Source_14146B900
{
    virtual void Slot0();
    virtual long long Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual Shared<Clock_14146B900> GetClock();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void SlotA();
    virtual void SlotB();
    virtual void SlotC();
    virtual void SlotD();
    virtual const Message_0000000141489AA0& GetContext();
};
__forceinline ProtoString_14132B2C0 Substr(const ProtoString_14132B2C0& t, unsigned long long nPos, unsigned long long nCount = ~0ull)
{
    unsigned long long nLeft = t.nSize - nPos;
    if (nCount < nLeft)
        nLeft = nCount;
    return ProtoString_14132B2C0(t.pData + nPos, nLeft);
}
__forceinline long long Milliseconds(const long long& n) { return n / 1000000; }
struct Metric_14146B900
{
    virtual void Slot0();
    virtual ProtoString_14132B2C0 GetTypeName() const;
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual int ByteSize() const;
    char a08[0x28];
    unsigned int nHas;                          // 0x30
    char a34[0x1c];
    long long nTime;                            // 0x50

    __forceinline void set_time(long long n) { nHas |= 2; nTime = n; }
};
struct Options_14146B900
{
    int nKind;                                  // 0x00
    int nPeriod;                                // 0x04
    char a08[0x10];
    ProtoString_14132B2C0 tName;                // 0x18
};
Shared<Metric_14146B900> sub_0000000141480210(const ProtoString_14132B2C0& tName, int nKind);   // 0x0000000141480210
struct IEvent_14146B900
{
    virtual ~IEvent_14146B900();
};
struct Event_14146B900
{
    virtual void Slot0();
    Weak<Source_14146B900> tSource;             // 0x08
    Shared<Clock_14146B900> tClock;             // 0x18
    long long nPeriod;                          // 0x28
    long long n30;                              // 0x30
    Shared<Metric_14146B900> tMetric;           // 0x38
    unsigned long long nEnvelope;               // 0x48
    unsigned long long nSize;                   // 0x50

    Event_14146B900(const Shared<Source_14146B900>& tSource, long long nTime, const Options_14146B900& tOptions);
};

__forceinline Shared<Metric_14146B900> Make(const ProtoString_14132B2C0& tName, long long nTime, int nKind)
{
    Shared<Metric_14146B900> tMetric(sub_0000000141480210(tName, nKind));
    tMetric.pObject->set_time(nTime);
    return tMetric;
}
__forceinline Shared<Metric_14146B900> MakeA(int nKind, const ProtoString_14132B2C0& tName, long long nTime, Clock_14146B900* pClock)
{
    if (nTime == 0)
    {
        long long n;
        nTime = Milliseconds(*pClock->Now(&n));
    }
    Shared<Metric_14146B900> tMetric(sub_0000000141480210(tName, nKind));
    tMetric.pObject->set_time(nTime);
    return tMetric;
}
__forceinline long long NowOf(Clock_14146B900* pClock)
{
    long long n;
    return Milliseconds(*pClock->Now(&n));
}
// 0x000000014146B900
Event_14146B900::Event_14146B900(const Shared<Source_14146B900>& tFrom, long long nTime, const Options_14146B900& tOptions)
    : tSource(tFrom), tClock(tFrom.pObject->GetClock()), nPeriod(tOptions.nPeriod), n30(tFrom.pObject->Slot1())
    , tMetric(Make(tOptions.tName, nTime != 0 ? nTime : NowOf(tClock.pObject), static_cast<const int&&>(tOptions.nKind)))
{
    const ProtoString_14132B2C0 tName(tMetric.pObject->GetTypeName());
    const unsigned long long nDot = RFind(tName, '.');
    if (nDot == ~0ull)
        nEnvelope = sub_0000000141463B90(ProtoString_14132B2C0("", 0), tName, tFrom.pObject->GetContext());
    else
        nEnvelope = sub_0000000141463B90(Substr(tName, 0, nDot), Substr(tName, nDot + 1), tFrom.pObject->GetContext());

    nSize = tMetric.pObject->ByteSize() + (nEnvelope + 1);
}
