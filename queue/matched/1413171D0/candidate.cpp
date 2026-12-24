extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

class RefCount_141316B60
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C

    void Decrement()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            if (_InterlockedDecrement(&nWeaks) == 0)
                DeleteThis();
        }
    }
};

struct SharedPtr_141316B60
{
    void* pObject;                  // 0x00
    RefCount_141316B60* pRefCount;  // 0x08

    void Reset()
    {
        RefCount_141316B60* pOld = pRefCount;
        pObject = nullptr;
        pRefCount = nullptr;
        if (pOld)
            pOld->Decrement();
    }
};

struct Object_141316B60
{
    SharedPtr_141316B60 tFirst;     // 0x00
    SharedPtr_141316B60 tSecond;    // 0x10
    char aMap[0x20];                // 0x20
};
void sub_0000000141316B60(Object_141316B60* pThis);   // 0x0000000141316B60

// A string that owns its buffer unless its capacity is negative.
struct String_1413171D0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    ~String_1413171D0()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Entry_1413171D0 : Object_141316B60
{
    ~Entry_1413171D0() { sub_0000000141316B60(this); }
};

struct Node_1413171D0
{
    Node_1413171D0* pNext;                          // 0x00
    String_1413171D0 tKey;                          // 0x08
    Entry_1413171D0 tValue;                         // 0x30
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table.
struct Iterator_1413171D0
{
    Node_1413171D0* pNode;
    Node_1413171D0** ppBucket;
    Node_1413171D0** ppEnd;

    Iterator_1413171D0(Node_1413171D0* p, Node_1413171D0** ppFirst, Node_1413171D0** ppLast) : pNode(p), ppBucket(ppFirst), ppEnd(ppLast) {}

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                return;
        }
    }
    void Next()
    {
        if (pNode > (Node_1413171D0*)0)
            pNode = pNode->pNext;
        if (pNode <= (Node_1413171D0*)0)
            SkipEmpty();
    }
};

struct Map_1413171D0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1413171D0** ppBuckets;              // 0x08
    unsigned long long nSize;               // 0x10

    Iterator_1413171D0 First()
    {
        Iterator_1413171D0 it(*ppBuckets, ppBuckets, ppBuckets + nBucketCount);
        if (!it.pNode)
            it.SkipEmpty();
        return it;
    }

    Iterator_1413171D0 End() { return Iterator_1413171D0(nullptr, ppBuckets + nBucketCount, ppBuckets + nBucketCount); }
    Iterator_1413171D0 Begin()
    {
        if (ppBuckets)
            return First();
        return End();
    }

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                Node_1413171D0* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node_1413171D0* pNext = pNode->pNext;
                    pNode->~Node_1413171D0();
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};

struct Object_1413171D0;
void sub_0000000141317010(Object_1413171D0* pThis);   // 0x0000000141317010

struct Object_1413171D0
{
    char pad000[0x158];
    Map_1413171D0 tEntries;                         // 0x158

    void sub_00000001413171D0();
};

// Drops every entry's second reference, runs 0x141317010, then empties the map.
// 0x00000001413171D0
void Object_1413171D0::sub_00000001413171D0()
{
    {
        for (Iterator_1413171D0 it = tEntries.Begin(); it.pNode > (Node_1413171D0*)0; it.Next())
            it.pNode->tValue.tSecond.Reset();
    }
    sub_0000000141317010(this);
    tEntries.Clear();
}
