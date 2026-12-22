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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

class RefCount_1413A58A0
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

struct SharedPtr_1413A58A0
{
    void* pObject;                  // 0x00
    RefCount_1413A58A0* pRefCount;  // 0x08

    void Reset()
    {
        RefCount_1413A58A0* pOld = pRefCount;
        pObject = nullptr;
        pRefCount = nullptr;
        if (pOld)
            pOld->Decrement();
    }
};

struct Object_1413A58A0
{
    SharedPtr_1413A58A0 tFirst;     // 0x00
    SharedPtr_1413A58A0 tSecond;    // 0x10
    char aMap[0x20];                // 0x20
};
void sub_00000001413A58A0(Object_1413A58A0* pThis);   // 0x00000001413A58A0

// A string that owns its buffer unless its capacity is negative.
struct String_1413A5F10
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    ~String_1413A5F10()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Entry_1413A5F10 : Object_1413A58A0
{
    ~Entry_1413A5F10() { sub_00000001413A58A0(this); }
};

struct Node_1413A5F10
{
    Node_1413A5F10* pNext;                          // 0x00
    String_1413A5F10 tKey;                          // 0x08
    Entry_1413A5F10 tValue;                         // 0x30
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table.
struct Iterator_1413A5F10
{
    Node_1413A5F10* pNode;
    Node_1413A5F10** ppBucket;
    Node_1413A5F10** ppEnd;

    Iterator_1413A5F10(Node_1413A5F10* p, Node_1413A5F10** ppFirst, Node_1413A5F10** ppLast) : pNode(p), ppBucket(ppFirst), ppEnd(ppLast) {}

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
        if (pNode > (Node_1413A5F10*)0)
            pNode = pNode->pNext;
        if (pNode <= (Node_1413A5F10*)0)
            SkipEmpty();
    }
};

struct Map_1413A5F10
{
    unsigned long long nBucketCount;        // 0x00
    Node_1413A5F10** ppBuckets;              // 0x08
    unsigned long long nSize;               // 0x10

    Iterator_1413A5F10 First()
    {
        Iterator_1413A5F10 it(*ppBuckets, ppBuckets, ppBuckets + nBucketCount);
        if (!it.pNode)
            it.SkipEmpty();
        return it;
    }

    Iterator_1413A5F10 End() { return Iterator_1413A5F10(nullptr, ppBuckets + nBucketCount, ppBuckets + nBucketCount); }
    Iterator_1413A5F10 Begin()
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
                Node_1413A5F10* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node_1413A5F10* pNext = pNode->pNext;
                    pNode->~Node_1413A5F10();
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};

struct Object_1413A5F10;
void sub_00000001413A5D50(Object_1413A5F10* pThis);   // 0x00000001413A5D50

struct Object_1413A5F10
{
    char pad000[0x158];
    Map_1413A5F10 tEntries;                         // 0x158

    void sub_00000001413A5F10();
};

// Drops every entry's second reference, runs 0x1413A5D50, then empties the map.
// 0x00000001413A5F10
void Object_1413A5F10::sub_00000001413A5F10()
{
    {
        for (Iterator_1413A5F10 it = tEntries.Begin(); it.pNode > (Node_1413A5F10*)0; it.Next())
            it.pNode->tValue.tSecond.Reset();
    }
    sub_00000001413A5D50(this);
    tEntries.Clear();
}
