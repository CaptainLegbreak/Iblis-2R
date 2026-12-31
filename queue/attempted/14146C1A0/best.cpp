#include <atomic>
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedDecrement)

int sub_000000014144F570();   // 0x000000014144F570

__forceinline int Dec(std::atomic<int>& n) { const int m = n.fetch_sub(1); return m - 1; }
__forceinline int Dec2(std::atomic<int>& n) { int m = n--; --m; return m; }
// The array's iterator: a pointer in a class of its own, as the original's container has it.
template <class T>
struct ArrayIterator
{
    T* p;
    ArrayIterator(T* pItem) : p(pItem) {}
    T& operator*() const { return *p; }
    ArrayIterator& operator++() { ++p; return *this; }
    bool operator!=(const ArrayIterator& tOther) const { return p != tOther.p; }
};
struct RefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    __forceinline bool IncrementIfNonZero()
    {
        int nCount;
        do
        {
            nCount = nUses;
            if (nCount == 0)
                return false;
        }
        while (!nUses.compare_exchange_weak(nCount, nCount + 1));
        return true;
    }
    __forceinline void Decref()
    {
        if (nUses.fetch_sub(1) - 1 == 0)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                DeleteThis();
        }
    }
};
struct ISender
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual bool Send();                    // 0x50
};
template<class T>
struct WeakPtr;
template<class T>
struct SharedPtr
{
    T* p;                                   // 0x00
    RefCount* pRep;                         // 0x08

    __forceinline SharedPtr() : p(nullptr), pRep(nullptr) {}
    __forceinline explicit SharedPtr(const WeakPtr<T>& t);
    __forceinline ~SharedPtr()
    {
        if (pRep)
            pRep->Decref();
    }
    explicit operator bool() const { return p != nullptr; }
};
template<class T>
struct WeakPtr
{
    T* p;                                   // 0x00
    RefCount* pRep;                         // 0x08

    __forceinline SharedPtr<T> Lock() const { return SharedPtr<T>(*this); }
};
template<class T>
__forceinline SharedPtr<T>::SharedPtr(const WeakPtr<T>& t)
    : p(nullptr), pRep(t.pRep)
{
    if (pRep && pRep->IncrementIfNonZero())
        p = t.p;
    else
        pRep = nullptr;
}
struct IMessage
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Reset();                   // 0x18
};
struct Items
{
    IMessage** pData;                       // 0x00
    int nCount;                             // 0x08

    IMessage** begin() const { return pData; }
    IMessage** end() const { return pData + nCount; }
    IMessage*& operator[](int i) const { return pData[i]; }
    int size() const { return nCount; }
    bool empty() const { return nCount == 0; }
};
struct Batch
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual int GetDelay();                 // 0x40
    char pad08[0x30];
    Items tItems;                           // 0x38

    bool IsEmpty() const { return tItems.size() == 0; }
    Items& GetItems() { return tItems; }
    void Clear()
    {
        Items& t = tItems;
        for (int i = 0; i < t.size(); ++i)
            t[i]->Reset();
        t.nCount = 0;
    }
};
struct Queue_14146C1A0
{
    void* p00;                              // 0x00
    WeakPtr<ISender> tSender;               // 0x08
    char pad18[0x20];
    Batch* pBatch;                          // 0x38
    char pad40[0x8];
    long long n48;                          // 0x48
    long long nNext;                        // 0x50

    bool sub_000000014146C1A0();
};
inline void Trace()
{
    if (sub_000000014144F570())
        sub_000000014144F570();
}

// Sends the waiting batch when its sender still lives, then empties it and works out when the next one goes.
// 0x000000014146C1A0
bool Queue_14146C1A0::sub_000000014146C1A0()
{
    bool bSent = false;
    const SharedPtr<ISender> pSender = tSender.Lock();
    if (pSender && pBatch->tItems.nCount)
    {
        bSent = pSender.p->Send();
        if (!bSent)
        {
            Trace();
            Items& t = pBatch->tItems;
            for (ArrayIterator<IMessage*> pp = t.begin(); pp != t.end(); ++pp)
                Trace();
        }
        else
        {
            Trace();
            Items& t = pBatch->tItems;
            for (ArrayIterator<IMessage*> pp = t.begin(); pp != t.end(); ++pp)
                Trace();
        }
        pBatch->Clear();
        nNext = pBatch->GetDelay() + (n48 + 1);
    }
    return bSent;
}
