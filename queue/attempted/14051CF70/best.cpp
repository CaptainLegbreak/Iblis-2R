extern "C" long _InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)
extern "C" int __iso_volatile_load32(const volatile int* pAddress);
#pragma intrinsic(__iso_volatile_load32)

struct RefCount_14051CF70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    bool IncrefNz()
    {
        long nCount = __iso_volatile_load32(reinterpret_cast<volatile int*>(&nUses));
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    void Decref()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            if (_InterlockedDecrement(&nWeaks) == 0)
                DeleteThis();
        }
    }
};

// A pointer locked from a weak reference: copying it clears it when the object has expired.
struct SharedPtr_14051CF70
{
    void* pObject;
    RefCount_14051CF70* pRefCount;

    SharedPtr_14051CF70(const SharedPtr_14051CF70& other)
    {
        pObject = other.pObject;
        pRefCount = other.pRefCount;
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    ~SharedPtr_14051CF70()
    {
        if (pRefCount)
            pRefCount->Decref();
    }
};

struct Value_14051CF70
{
    Value_14051CF70(const Value_14051CF70&) = default;
    void* pKey;                         // 0x00
    unsigned long long n08;             // 0x08
    SharedPtr_14051CF70 tShared;        // 0x10
};

struct Node_14051CF70
{
    Node_14051CF70* pNext;              // 0x00
    Value_14051CF70 tValue;             // 0x08
};

struct Iterator_14051CF70
{
    Node_14051CF70* pNode;
    Node_14051CF70** pBucket;
    Node_14051CF70** pBucketEnd;

    Value_14051CF70& operator*() const { return pNode->tValue; }
    bool operator!=(const Iterator_14051CF70& other) const { return pNode != other.pNode; }
    Iterator_14051CF70& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (pNode == nullptr)
        {
            for (++pBucket; pBucket < pBucketEnd; ++pBucket)
            {
                pNode = *pBucket;
                if (pNode)
                    break;
            }
        }
        return *this;
    }
};

struct Array_14051CF70
{
    void** pData;                               // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bExternal : 1;
};

struct Grow_00000001401F2980;
void sub_00000001401F2980(Grow_00000001401F2980* pThis, unsigned long long nCount);   // 0x00000001401F2980

struct BackInserter_14051CF70
{
    Array_14051CF70* pArray;

    explicit BackInserter_14051CF70(Array_14051CF70* p) : pArray(p) {}
    BackInserter_14051CF70& operator=(void* const& pValue)
    {
        Array_14051CF70* pThis = pArray;
        unsigned long long nIndex = &pValue - pThis->pData;
        if (pThis->nCount == pThis->nCapacity)
            sub_00000001401F2980((Grow_00000001401F2980*)pThis, pThis->nCapacity + 1);
        void** pSlot = pThis->pData + pThis->nCount;
        if (nIndex < pThis->nCount)
            *pSlot = pThis->pData[nIndex];
        else
            *pSlot = pValue;
        ++pThis->nCount;
        return *this;
    }
    BackInserter_14051CF70& operator*() { return *this; }
    BackInserter_14051CF70& operator++() { return *this; }
};

struct KeyOf_14051CF70
{
    void* operator()(const Value_14051CF70& tEntry) const { Value_14051CF70 tValue = tEntry; return tValue.pKey; }
};

// Copies the key of every entry in [first, last) to the back of the array.
// 0x000000014051CF70
BackInserter_14051CF70 sub_000000014051CF70(Iterator_14051CF70 first, Iterator_14051CF70 last, BackInserter_14051CF70 dest, KeyOf_14051CF70 fnKey)
{
    while (first != last)
    {
        *dest = fnKey(*first);
        ++dest;
        ++first;
    }
    return dest;
}
