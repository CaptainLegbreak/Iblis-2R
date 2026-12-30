// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nValue, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0c

    // Takes a use, unless the last one is gone.
    __forceinline bool TryAddRef()
    {
        long n = nUses;
        while (n)
        {
            const long nSeen = _InterlockedCompareExchange(&nUses, n + 1, n);
            if (nSeen == n)
                return true;
            n = nSeen;
        }
        return false;
    }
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
__forceinline long Drop(volatile long* const pn) { return _InterlockedExchangeAdd(pn, -1); }

struct Message_14145A7D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual unsigned long long ByteSize();
};
struct Weak
{
    Message_14145A7D0* pObject;             // 0x00
    IRefCount* pRep;                        // 0x08

};
struct Shared
{
    Message_14145A7D0* pObject;             // 0x00
    IRefCount* pRep;                        // 0x08

    __forceinline bool operator!() const { return pObject == nullptr; }
    __forceinline explicit Shared(const Weak& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->TryAddRef())
            pObject = nullptr;
    }
    __forceinline ~Shared()
    {
        IRefCount* const p = pRep;
        if (p)
            p->Release();
    }
};
struct Node_14145AD60
{
    Node_14145AD60* pParent;                          // 0x00
    Node_14145AD60* pLeft;                            // 0x08
    Node_14145AD60* pRight;                           // 0x10
    bool bBlack;                            // 0x18
    Weak tValue;                            // 0x20
};
// The next node in the order.
__forceinline Node_14145AD60* Next(Node_14145AD60* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
        return pNode;
    }
    Node_14145AD60* pParent = pNode->pParent;
    while (pNode == pParent->pRight)
    {
        pNode = pParent;
        pParent = pParent->pParent;
    }
    return pNode->pRight != pParent ? pParent : pNode;
}
struct Iterator_14145AD60
{
    Node_14145AD60* pNode;                            // 0x00

    __forceinline explicit Iterator_14145AD60(Node_14145AD60* p) : pNode(p) {}
    __forceinline bool operator!=(const Iterator_14145AD60& t) const { return pNode != t.pNode; }
    __forceinline Iterator_14145AD60& operator++() { pNode = Next(pNode); return *this; }
    __forceinline const Weak& operator*() const { return pNode->tValue; }
};
struct Set_14145AD60
{
    Node_14145AD60* pRoot;                            // 0x00
    Node_14145AD60* pLeftmost;                        // 0x08
    Node_14145AD60* pRightmost;                       // 0x10
    bool bBlack;                            // 0x18
    unsigned long long nCount;              // 0x20

    __forceinline Iterator_14145AD60 begin() { return Iterator_14145AD60(pLeftmost); }
    __forceinline Iterator_14145AD60 end() { return Iterator_14145AD60(reinterpret_cast<Node_14145AD60*>(this)); }
};

struct Object_14146F2F0;
struct Control_14146F2F0;
// A shared reference, made from one that may have lost its object.
struct Ref_14146F2F0
{
    Object_14146F2F0* pObject;              // 0x00
    Control_14146F2F0* pControl;            // 0x08

    template <class T>
    __forceinline explicit Ref_14146F2F0(const T& t) : pObject(reinterpret_cast<Object_14146F2F0*>(t.pObject)), pControl(reinterpret_cast<Control_14146F2F0*>(t.pRep))
    {
        if (t.pRep && !t.pRep->TryAddRef())
            pObject = nullptr;
    }
    Ref_14146F2F0(const Ref_14146F2F0& t);
    ~Ref_14146F2F0();
};
struct Registry_14146F2F0
{
    unsigned long long Remove(Ref_14146F2F0 pObject);   // 0x000000014146F2F0
};
struct Table_14146F460;
unsigned long long sub_000000014146F460(Table_14146F460* p);   // 0x000000014146F460

struct Source_0000000141462BA0;
struct Owner_0000000141462BA0
{
    void Add(Source_0000000141462BA0* pSource);   // 0x0000000141462BA0
};
struct Source_0000000141462C30;
struct Owner_0000000141462C30
{
    void Add(Source_0000000141462C30* pSource);   // 0x0000000141462C30
};
extern "C" char __iso_volatile_load8(const volatile char* pAddress);
#pragma intrinsic(__iso_volatile_load8)
struct State_141464020
{
    char a00[0x10];
    char bStopped;                          // 0x10: other threads set it; read without ordering, as the library writes it

    __forceinline bool IsStopped() const { return __iso_volatile_load8(&bStopped) != 0; }
};
struct Config_1414517C0
{
    char a000[0x1D0];
    bool b1D0;                              // 0x1D0
};
struct Entry_0000000141462B20
{
    unsigned char aUnknown000[0x50];
    unsigned long long nRejected;           // 0x50
    unsigned char aUnknown058[0x1E0 - 0x58];
    unsigned long long nPending;            // 0x1E0
};
struct Metrics_14145A970
{
    Entry_0000000141462B20 aEntries[2];     // 0x000

    __forceinline void CountRejected()
    {
        for (Entry_0000000141462B20& t : aEntries)
            ++t.nRejected;
    }
};
struct Listener_141457350
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool Queue(const Shared& tMessage);
};
int sub_000000014144F570();   // 0x000000014144F570
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Batch_14145A970
{
    Set_14145AD60* pObject;                 // 0x00
    IRefCount* pRep;                        // 0x08
};
struct Sender_141457350
{
    char a00[0x10];
    Listener_141457350* pListener;          // 0x10
    Registry_14146F2F0* pBatches;           // 0x18
    State_141464020* pState;                // 0x20
    Metrics_14145A970* pMetrics;            // 0x28
    Config_1414517C0* pConfig;              // 0x30

    void sub_0000000141457350(const Batch_14145A970& tBatch);
};

// Gives up a batch that the request handler turned away: counts it, queues each message again where that is allowed, and forgets it.
// 0x0000000141457350
void Sender_141457350::sub_0000000141457350(const Batch_14145A970& tBatch)
{
    if (!tBatch.pObject)
        return;
    pMetrics->CountRejected();
    if (sub_000000014144F570() && sub_000000014144F570() <= 4)
        sub_0000000140B57020("Telemetry", 4, "<>", 0, "Failed to send messages, http request handler lost %zu messages(s).", tBatch.pObject->nCount);
    for (const Weak& tWeak : *tBatch.pObject)
    {
        Shared tMessage(tWeak);
        if (!pState->IsStopped() && pConfig->b1D0)
        {
            if (pListener->Queue(tMessage))
                reinterpret_cast<Owner_0000000141462BA0*>(pMetrics)->Add(reinterpret_cast<Source_0000000141462BA0*>(tMessage.pObject));
        }
        else
            reinterpret_cast<Owner_0000000141462C30*>(pMetrics)->Add(reinterpret_cast<Source_0000000141462C30*>(tMessage.pObject));
    }
    pBatches->Remove(Ref_14146F2F0(tBatch));
    Entry_0000000141462B20* pEntry = pMetrics->aEntries;
    Entry_0000000141462B20* const pEnd = pEntry + 2;
    const unsigned long long nPending = sub_000000014146F460(reinterpret_cast<Table_14146F460*>(pBatches));
    for (; pEntry != pEnd; ++pEntry)
        pEntry->nPending = nPending;
}
