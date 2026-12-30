// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                        // 0x08
    volatile long nWeaks;                       // 0x0c

    __forceinline bool TryAddUse()
    {
        long n = nUses;
        while (n != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, n + 1, n);
            if (nOld == n)
                return true;
            n = nOld;
        }
        return false;
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
};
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
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline String_1400357E0() : nSize(0)
    {
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
     __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    __forceinline String_1400357E0(const char* sz) { sub_000000014005CDB0(this, sz, Length(sz)); }
    __forceinline String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    __forceinline String_1400357E0(String_1400357E0&& other)
    {
        if (!other.bNotOwned)
        {
            pData = other.pData;
            bNotOwned = 0;
            nSize = other.nSize;
            nCapacity = other.nCapacity;
            other.pData = other.aBuffer;
            other.nSize = 0;
            other.nCapacity = 15;
            other.bNotOwned = 1;
            other.pData[0] = 0;
        }
        else
            sub_000000014005CDB0(this, other.pData, other.nSize);
    }
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
struct ProtoString_14132B2C0;
struct Tags_14146E400;
struct Clock_14146E400
{
    virtual void Slot0();
    virtual long long* Now(long long* pn);
};
struct ClockRef_14146E400 { Clock_14146E400* pObject; void* pRep; };
struct Object_14148CB20
{
    char a00[0x30];
    unsigned int aHasBits[1];                   // 0x30
    void* pName;                                // 0x38
    long long nTime;                            // 0x40

    __forceinline bool has_time() const { return (aHasBits[0] & 2) != 0; }
    __forceinline bool HasBit(unsigned int n) const { return (*&aHasBits[0] & n) != 0; }
    __forceinline void Has(unsigned int n) { unsigned int* const p = &aHasBits[0]; *p &= n; }
    __forceinline void clear_time()
    {
        nTime = 0;
        unsigned int* const p = &aHasBits[0];
        *p &= ~2u;
    }
};
void Delete(void* p);
template <class T> struct Unique
{
    T* p;                                       // 0x00

    __forceinline explicit Unique(T* p) : p(p) {}
    __forceinline T* release() { T* const q = p; p = nullptr; return q; }
    __forceinline Unique(Unique&& t) : p(t.p) { t.p = nullptr; }
    __forceinline T* operator->() const { return p; }
    __forceinline ~Unique() { if (p) Delete(p); }
};
// noalias (non-original): link-time code generation knew that this callee keeps no address of the result's slot.
__declspec(noalias) Unique<Object_14148CB20> sub_000000014146E400(const ProtoString_14132B2C0& tName, const Tags_14146E400& tTags, long long nTime, double dValue, int nKind, const ClockRef_14146E400& tClock);   // 0x000000014146E400
struct Tags_14146E6D0
{
    const Tags_14146E400* pObject;              // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline Tags_14146E6D0(const Tags_14146E6D0& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->TryAddUse())
            pObject = nullptr;
    }
    __forceinline ~Tags_14146E6D0()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Key_14146E6D0
{
    String_1400357E0 tName;                     // 0x00
    Tags_14146E6D0 tTags;                       // 0x28
    int nKind;                                  // 0x38
};
struct Node_14146E6D0
{
    Node_14146E6D0* pParent;                    // 0x00
    Node_14146E6D0* pLeft;                      // 0x08
    Node_14146E6D0* pRight;                     // 0x10
    int nColor;                                 // 0x18
    unsigned long long nKey;                    // 0x20: the time in seconds, or 0
    char a28[8];
    double dValue;                              // 0x30
};
__forceinline Node_14146E6D0* Next(Node_14146E6D0* x)
{
    if (x->pRight)
    {
        x = x->pRight;
        while (x->pLeft)
            x = x->pLeft;
        return x;
    }
    Node_14146E6D0* y = x->pParent;
    while (x == y->pRight)
    {
        x = y;
        y = y->pParent;
    }
    if (x->pRight != y)
        x = y;
    return x;
}
struct Iterator_14146E6D0
{
    Node_14146E6D0* pNode;

    __forceinline bool operator!=(const Iterator_14146E6D0& t) const { return pNode != t.pNode; }
    __forceinline Node_14146E6D0* operator->() const { return pNode; }
    __forceinline Iterator_14146E6D0& operator++()
    {
        pNode = Next(pNode);
        return *this;
    }
};
struct Values_14146E6D0
{
    Node_14146E6D0* pRoot;                      // 0x00
    Node_14146E6D0* pFirst;                     // 0x08
    Node_14146E6D0* pLast;                      // 0x10

    __forceinline Iterator_14146E6D0 begin() const { return { pFirst }; }
    __forceinline Iterator_14146E6D0 end() const { return { reinterpret_cast<Node_14146E6D0*>(const_cast<Values_14146E6D0*>(this)) }; }
    __forceinline Iterator_14146E6D0 upper_bound(unsigned long long n) const
    {
        Node_14146E6D0* pEnd = end().pNode;
        for (Node_14146E6D0* p = pRoot; p != nullptr;)
        {
            if (n < p->nKey)
            {
                pEnd = p;
                p = p->pLeft;
            }
            else
                p = p->pRight;
        }
        return { pEnd };
    }
};
struct Optional_14146E6D0
{
    unsigned long long nValue;                  // 0x00
    bool bHasValue;                             // 0x08
};
struct Sink_14146E6D0
{
    virtual void Slot0();
    virtual void Add(Unique<Object_14148CB20> tMetric);
    virtual void Finish(unsigned long long nTime);
};
__forceinline long long Milliseconds(const long long& n) { return n / 1000000; }
struct Exporter_14146E6D0
{
    void* p00;                                  // 0x00
    Optional_14146E6D0 tTime;                   // 0x08
    Optional_14146E6D0 tUntil;                  // 0x18
    Sink_14146E6D0* pSink;                      // 0x28
    ClockRef_14146E400 tClock;                  // 0x30

    __forceinline unsigned long long Time() const
    {
        if (tTime.bHasValue)
            return tTime.nValue;
        long long n;
        return Milliseconds(*tClock.pObject->Now(&n));
    }
    void sub_000000014146E6D0(const Key_14146E6D0& tKey, const Values_14146E6D0& tValues);
};
// Hands on the message for each value that a metric has, up to a time when there is one.
// 0x000000014146E6D0
void Exporter_14146E6D0::sub_000000014146E6D0(const Key_14146E6D0& tKey, const Values_14146E6D0& tValues)
{
    if (!pSink)
        return;
    const Iterator_14146E6D0 tEnd = tUntil.bHasValue ? tValues.upper_bound(tUntil.nValue / 1000) : tValues.end();
    for (Iterator_14146E6D0 it = tValues.begin(); it != tEnd; ++it)
    {
        const unsigned long long nKey = it->nKey;
        const double dValue = it->dValue;
        const unsigned long long nTime = nKey != 0 ? nKey * 1000 : Time();
        const String_1400357E0 tName(tKey.tName);
        const Tags_14146E6D0 tTags(tKey.tTags);
        Unique<Object_14148CB20> tMetric(sub_000000014146E400(reinterpret_cast<const ProtoString_14132B2C0&>(tName), *tTags.pObject, nTime, dValue, tKey.nKind, tClock));
        Object_14148CB20* const& pMetric = tMetric.p;
        if (tTime.bHasValue && pMetric->has_time() && tTime.nValue / 15000 * 15000 == static_cast<unsigned long long>(pMetric->nTime) / 15000 * 15000)
            pMetric->clear_time();
        pSink->Add(Unique<Object_14148CB20>(tMetric.release()));
    }
    pSink->Finish(Time());
}
