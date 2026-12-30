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
IAllocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator, seen through the interface this unit names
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

struct String_000000014005D040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;       // the top bit: the characters are in the local buffer
    char aBuffer[16];                       // 0x18

    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
    __forceinline ~String_000000014005D040()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator* const pAllocator = sub_0000000140B3AC60();
            pAllocator->Free(pAllocation);
        }
    }
};
struct Message_14145A7D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual String_000000014005D040 GetName();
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
    __forceinline Shared(Shared&& t) : pObject(t.pObject), pRep(t.pRep)
    {
        t.pObject = nullptr;
        t.pRep = nullptr;
    }
    __forceinline ~Shared()
    {
        if (pRep)
            {
            IRefCount* const p = pRep;
            p->Release();
            }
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
struct Set_14145AD60
{
    Node_14145AD60* pRoot;                            // 0x00
    Node_14145AD60* pLeftmost;                        // 0x08
    Node_14145AD60* pRightmost;                       // 0x10
    bool bBlack;                            // 0x18
    unsigned long long nCount;              // 0x20

    __forceinline Iterator_14145AD60 begin() const { return Iterator_14145AD60(pLeftmost); }
    __forceinline Iterator_14145AD60 end() const { return Iterator_14145AD60(reinterpret_cast<Node_14145AD60*>(const_cast<Set_14145AD60*>(this))); }
};
struct Element_14145B3E0
{
    String_000000014005D040 tName;          // 0x00
    Shared tMessage;                        // 0x28

    __forceinline Element_14145B3E0(String_000000014005D040&& a, const Weak& b) : tName(static_cast<String_000000014005D040&&>(a)), tMessage(b) {}
    __forceinline Element_14145B3E0(Element_14145B3E0&& t) : tName(static_cast<String_000000014005D040&&>(t.tName)), tMessage(static_cast<Shared&&>(t.tMessage)) {}
};
struct Array_14145B3E0
{
    Element_14145B3E0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Array_14145B3E0() : pData(nullptr), nSize(0) { nCapacity = 0; bNotOwned = 0; }

    Array_14145B3E0(const Array_14145B3E0& t);
    __forceinline void push_back(Element_14145B3E0&& t);
};
void sub_000000014145B3E0(Array_14145B3E0* pArray, unsigned long long nRequired);   // 0x000000014145B3E0
__forceinline void Array_14145B3E0::push_back(Element_14145B3E0&& t)
{
    if (nSize == nCapacity)
        sub_000000014145B3E0(this, nCapacity + 1);
    new (pData + nSize) Element_14145B3E0(static_cast<Element_14145B3E0&&>(t));
    ++nSize;
}

// Lists the messages of a batch with their names.
// 0x000000014145B170
Array_14145B3E0 sub_000000014145B170(const Set_14145AD60& tBatch)
{
    Array_14145B3E0 tList;
    sub_000000014145B3E0(&tList, tBatch.nCount);
    for (const Weak& tWeak : tBatch)
    {
        tList.push_back(Element_14145B3E0(tWeak.pObject->GetName(), tWeak));
    }
    return tList;
}
