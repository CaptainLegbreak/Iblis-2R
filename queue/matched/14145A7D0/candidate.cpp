// iblis: std:c++17
#include <new>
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
    InsertResult sub_000000014145AD60(const Shared& tValue);   // 0x000000014145AD60
};
struct Listener_14145A7D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void OnDropped(const Shared& tMessage);
};
struct Options_14145A7D0
{
    char a00[0x1e0];
    unsigned long long nMaxSize;            // 0x1e0
};
unsigned long long sub_00000001414703B0(unsigned long long nSize);   // 0x00000001414703B0

__forceinline unsigned long long Framed(unsigned long long n) { return n + sub_00000001414703B0(n); }
__forceinline unsigned long long Size(const Shared& t) { const unsigned long long n = t.pObject->ByteSize(); return n + sub_00000001414703B0(n); }
struct Batcher_14145A7D0
{
    char a00[0x18];
    Options_14145A7D0* pOptions;            // 0x18
    char a20[0xb0 - 0x20];
    Listener_14145A7D0* pListener;          // 0xb0

    __forceinline const unsigned long long& GetMax() const { return pOptions->nMaxSize; }
    Set_14145AD60 sub_000000014145A7D0(Set_14145AD60& tFrom);
};

// Picks the messages that fit in one send together; the listener hears of those that don't.
// 0x000000014145A7D0
Set_14145AD60 Batcher_14145A7D0::sub_000000014145A7D0(Set_14145AD60& tFrom)
{
    Set_14145AD60 tBatch;
    unsigned long long nTotal = 0;
    for (Iterator_14145AD60 it = tFrom.begin(); it != tFrom.end(); ++it)
    {
        const Weak& tWeak = *it;
        Shared tMessage(tWeak);
        if (!tMessage.pObject)
            continue;
        const unsigned long long nFramed = Size(tMessage);
        if (nFramed + nTotal > pOptions->nMaxSize)
        {
            pListener->OnDropped(tMessage);
            continue;
        }
        nTotal = nFramed + nTotal;
        tBatch.sub_000000014145AD60(tMessage);
    }
    return tBatch;
}
