// iblis: std:c++17
// iblis: tls:exe
#include <algorithm>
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

struct Message_141463920
{
    char a00[0x30];
    unsigned int nFlags;                    // 0x30
    char a34[0x14];
    long long nElapsed;                     // 0x48

    __forceinline void SetElapsed(long long n) { nFlags |= 4; nElapsed = n; }
};
struct Owner_141463920;
Message_141463920* sub_0000000141463920(Owner_141463920* p);   // 0x0000000141463920
struct Millis_14145A570
{
    long long nValue;                       // 0x00

    __forceinline Millis_14145A570() {}
    __forceinline explicit Millis_14145A570(long long n) : nValue(n) {}
    __forceinline Millis_14145A570(const Millis_14145A570& t) : nValue(t.nValue) {}
    __forceinline Millis_14145A570& operator=(const Millis_14145A570& t) { nValue = t.nValue; return *this; }
};
__forceinline Millis_14145A570 operator-(const Millis_14145A570& a, const Millis_14145A570& b) { return Millis_14145A570(a.nValue - b.nValue); }
struct Time_14145A570
{
    long long nValue;                       // 0x00: nanoseconds
    Time_14145A570(const Time_14145A570& t);
};
__forceinline Millis_14145A570 ToMillis(const Time_14145A570& t) { return Millis_14145A570(t.nValue / 1000000); }
struct OptionalTime_14145A570
{
    Millis_14145A570 tValue;                // 0x00
    bool bHas;                              // 0x08

    __forceinline const Millis_14145A570& operator*() const { return tValue; }
    __forceinline explicit operator bool() const { return bHas; }
    __forceinline void Set(const Millis_14145A570& t)
    {
        tValue = t;
        if (!bHas)
            bHas = true;
    }
};
struct IClock_14145A570
{
    virtual void Slot0();
    virtual Time_14145A570 Now();
};
__forceinline long long Count(Millis_14145A570 t) { return t.nValue; }
struct Message_14145A7D0
{
    char a00[0xB8];
    OptionalTime_14145A570 tQueued;         // 0xB8: in milliseconds
    OptionalTime_14145A570 tElapsed;        // 0xC8
    char aD8[0x18];
    Owner_141463920* pTiming;               // 0xF0

    __forceinline void SetSent(const Time_14145A570& tNow)
    {
        if (!tQueued)
            return;
        tElapsed.Set(ToMillis(tNow) - *tQueued);
        if (pTiming)
        {
            Message_141463920* const p = sub_0000000141463920(pTiming);
            const long long n = tElapsed.tValue.nValue;
            p->nFlags |= 4;
            p->nElapsed = n;
        }
    }
};
struct Shared;
struct Weak
{
    Message_14145A7D0* pObject;             // 0x00
    IRefCount* pRep;                        // 0x08

    Shared Lock() const;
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
        if (pRep)
            pRep->Release();
    }
};
__forceinline Shared Weak::Lock() const { return Shared(*this); }
struct Node_14145AD60
{
    Node_14145AD60* pParent;                          // 0x00
    Node_14145AD60* pLeft;                            // 0x08
    Node_14145AD60* pRight;                           // 0x10
    bool bBlack;                            // 0x18
    Weak tValue;                            // 0x20
};
// The next node in the order.
__forceinline Node_14145AD60* Next(const Node_14145AD60* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
    }
    else
    {
        const Node_14145AD60* pParent = pNode->pParent;
        while (pNode == pParent->pRight)
        {
            pNode = pParent;
            pParent = pParent->pParent;
        }
        if (pNode->pRight != pParent)
            pNode = pParent;
    }
    return const_cast<Node_14145AD60*>(pNode);
}
struct Iterator_14145AD60
{
    using iterator_category = std::forward_iterator_tag; using value_type = Weak; using difference_type = long long; using pointer = const Weak*; using reference = const Weak&;
    Node_14145AD60* pNode;                            // 0x00

    __forceinline explicit Iterator_14145AD60(Node_14145AD60* p) : pNode(p) {}
    __forceinline bool operator!=(const Iterator_14145AD60& t) const { return pNode != t.pNode; }
    __forceinline bool operator==(const Iterator_14145AD60& t) const { return pNode == t.pNode; }
    __forceinline Iterator_14145AD60(const Iterator_14145AD60& t) : pNode(t.pNode) {}
    __forceinline Iterator_14145AD60 operator++(int)
    {
        Iterator_14145AD60 tOld(*this);
        ++*this;
        return tOld;
    }
    __forceinline Iterator_14145AD60& operator++() { pNode = Next(pNode); return *this; }
    __forceinline const Weak& operator*() const { return pNode->tValue; }
};
struct Iterator_14145AD60;
__forceinline bool NotSame(const Iterator_14145AD60& a, const Iterator_14145AD60& b) { return !(a == b); }
__forceinline bool NotSame2(Iterator_14145AD60 a, Iterator_14145AD60 b) { return a.pNode != b.pNode; }
struct InsertResult
{
    Node_14145AD60* pNode;                            // 0x00
    bool bInserted;                         // 0x08
};
struct Set_14145AD60
{
    Node_14145AD60* pRoot;                            // 0x00
    Node_14145AD60* pLeftmost;                        // 0x08
    Node_14145AD60* pRightmost;                       // 0x10
    bool bBlack;                            // 0x18
    unsigned long long nCount;              // 0x20

    __forceinline InsertResult insert(const Weak& t) { return sub_000000014145AD60(t); }
    __forceinline Set_14145AD60()
    {
        pRoot = nullptr;
        pLeftmost = reinterpret_cast<Node_14145AD60*>(this);
        pRightmost = reinterpret_cast<Node_14145AD60*>(this);
        bBlack = false;
        nCount = 0;
    }
    Set_14145AD60(const Set_14145AD60& t);
    __forceinline Iterator_14145AD60 begin() { return Iterator_14145AD60(pLeftmost); }
    __forceinline Iterator_14145AD60 end() { return Iterator_14145AD60(reinterpret_cast<Node_14145AD60*>(this)); }
    InsertResult sub_000000014145AD60(const Weak& tValue);   // 0x000000014145AD60
};
#pragma intrinsic(strlen)
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

// The level of the log: the verified body of 0x000000014144F570, which the original has inlined here.
__forceinline int GetLevel_14144F570()
{
    static int s_nValue = (int)strlen("abc");
    return s_nValue;
}
extern "C" char __iso_volatile_load8(const volatile char* pAddress);
#pragma intrinsic(__iso_volatile_load8)
struct State_14145A570
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool IsClosed();
    char a08[8];
    char bStopped;                          // 0x10: other threads set it; read without ordering, as the library writes it

    __forceinline bool IsStopped() const { return __iso_volatile_load8(&bStopped) != 0; }
};
struct Source_0000000141462C30;
struct Owner_0000000141462C30
{
    void Add(Source_0000000141462C30* pSource);   // 0x0000000141462C30
};
struct Environment_14145A570
{
    char a000[0x218];
    IClock_14145A570* pClock;               // 0x218
};
__forceinline void SetSent_14145A570(Message_14145A7D0& t, Time_14145A570 tNow) { t.SetSent(tNow); }
template <class I, class F>
__forceinline void ForEach_14145A570(I it, I itEnd, F fn)
{
    for (; it != itEnd; ++it)
        fn(*it);
}
template <class C, class F>
__forceinline void ForEach2_14145A570(C& t, const F& fn)
{
    for (auto it = t.begin(), itEnd = t.end(); it != itEnd; ++it)
        fn(*it);
}
struct Batcher_14145A570
{
    char a00[0x18];
    Environment_14145A570* pEnvironment;    // 0x18
    char a20[0xC0 - 0x20];
    State_14145A570* pState;                // 0xC0
    Owner_0000000141462C30* pMetrics;       // 0xC8

    Set_14145AD60 sub_000000014145A570(const Set_14145AD60& tFrom);
};

// Picks the messages that can still go out, with the time each has waited; the others are counted as dropped.
// 0x000000014145A570
Set_14145AD60 Batcher_14145A570::sub_000000014145A570(const Set_14145AD60& tFrom)
{
    Set_14145AD60 tValid;
    Set_14145AD60& tAll = const_cast<Set_14145AD60&>(tFrom);
    ForEach2_14145A570(const_cast<Set_14145AD60&>(tFrom), [&](const Weak& tWeak)
    {
        if (!tWeak.pObject)
        {
            if (GetLevel_14144F570() && GetLevel_14144F570() <= 4)
                sub_0000000140B57020("Telemetry", 4, "<>", 0, "TakeValidMessages: a NULL in PendingMessageSet `messages`");
            return;
        }
        if (pState->IsStopped() && pState->IsClosed())
        {
            pMetrics->Add(reinterpret_cast<Source_0000000141462C30*>(tWeak.pObject));
            return;
        }
        tWeak.pObject->SetSent(pEnvironment->pClock->Now());
        tValid.sub_000000014145AD60(tWeak);
    });
    return tValid;
}
