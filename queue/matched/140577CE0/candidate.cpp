
// 0x140545710's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140545710 {
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

// A shared control block: strong and weak counts; slot 2 destroys the object, slot 3 frees the block.
struct RefCount_140545710
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long nUses;    // 0x08
    long nWeaks;   // 0x0C

    // Drops a strong reference: the last one destroys the object, then drops the weak reference it held.
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            {
                DeleteThis();
            }
        }
    }
};

// A shared pointer: the object and its control block.
struct Shared_140545710
{
    void* pObject;          // 0x00
    RefCount_140545710* pRefCount;  // 0x08

    ~Shared_140545710()
    {
        if (pRefCount)
        {
            pRefCount->Release();
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_140545710
{
    Node_140545710* pNext;   // 0x00
    char aPad08[0x8];
    Shared_140545710 tShared10;   // 0x10
};

// A chained hash table: its bucket count and bucket array.
struct Map_140545710
{
    unsigned long long nBuckets;   // 0x00
    Node_140545710** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x0000000140545710
static __declspec(noinline) void sub_0000000140545710(Map_140545710* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_140545710* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_140545710* pNext = pNode->pNext;
                pNode->~Node_140545710();
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140BB4BD0()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
}
// Swaps elements i and j of a vector of 0x20-byte hash maps by moving through a temporary: each move takes over
// the buckets and the count and empties the source; each assignment first clears the target.

struct Map_140545710;
__forceinline void call_140545710(Map_140545710* a0) { callee_140545710::sub_0000000140545710((callee_140545710::Map_140545710*)a0); }

// non-original: a one-member class around the count keeps its load in place, as in 0x140575D60.
struct One_140577CE0
{
    unsigned long long v;

    One_140577CE0() = default;
    __forceinline One_140577CE0(unsigned long long x) : v(x) {}
    __forceinline operator unsigned long long&() { return v; }
    __forceinline operator const unsigned long long&() const { return v; }
};

struct Map_140545710
{
    unsigned long long nBuckets;        // 0x00
    void** ppBuckets;                   // 0x08
    One_140577CE0 nCount;               // 0x10
    float fMaxLoad;                     // 0x18

    Map_140545710(Map_140545710&& tOther)
    {
        nBuckets = tOther.nBuckets;
        fMaxLoad = tOther.fMaxLoad;
        nCount = tOther.nCount;
        ppBuckets = tOther.ppBuckets;
        tOther.nCount = 0;
        tOther.ppBuckets = nullptr;
    }
    Map_140545710& operator=(Map_140545710&& tOther)
    {
        call_140545710(this);
        nBuckets = tOther.nBuckets;
        fMaxLoad = tOther.fMaxLoad;
        nCount = tOther.nCount;
        ppBuckets = tOther.ppBuckets;
        tOther.nCount = 0;
        tOther.ppBuckets = nullptr;
        return *this;
    }
    ~Map_140545710() { call_140545710(this); }
};

struct Owner_140577CE0
{
    char _unk0x00[0x38];
    Map_140545710* pFirst;              // 0x38
    Map_140545710* pLast;               // 0x40

    void Swap(unsigned long long i, unsigned long long j);
};

// 0x0000000140577CE0
void Owner_140577CE0::Swap(unsigned long long i, unsigned long long j)
{
    Map_140545710& rFirst = pFirst[i];
    Map_140545710& rSecond = pFirst[j];
    Map_140545710 tTemp(static_cast<Map_140545710&&>(rFirst));
    rFirst = static_cast<Map_140545710&&>(rSecond);
    rSecond = static_cast<Map_140545710&&>(tTemp);
}
