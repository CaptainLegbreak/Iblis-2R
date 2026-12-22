#include "D2R/Allocator.h"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Message_141226EB0;
void sub_0000000141226EB0(Message_141226EB0* pMessage);   // 0x0000000141226EB0
struct Member_1403231B0;
void sub_00000001403231B0(Member_1403231B0* pMember);   // 0x00000001403231B0

struct Head_141127800
{
    char a[0x30];
    ~Head_141127800() { sub_0000000141226EB0((Message_141226EB0*)this); }
};
struct Tail_141127800
{
    char a[0x08];
    ~Tail_141127800() { sub_00000001403231B0((Member_1403231B0*)this); }
};
// The value the map owns, made with the default allocator.
struct Value_141127800
{
    Head_141127800 tHead;                   // 0x00
    Tail_141127800 tTail;                   // 0x30
};

struct Held_140064BE0
{
    virtual void Destroy(int nFlags);
};
struct Tagged14005F1C0
{
    union
    {
        unsigned long long nValue;          // the held object's address, bit 0 set when it is on the heap
        unsigned char bHeap : 1;
    };
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// A bound function: the held object sits inside, or on the heap when bit 0 is set.
struct Function_141127800
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline ~Function_141127800()
    {
        Held_140064BE0* pHeld = tTagged.bHeap ? (Held_140064BE0*)(tTagged.nValue & ~1ull) : (Held_140064BE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30

struct Node_141127800
{
    Node_141127800* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Value_141127800* pValue;                // 0x10
};

struct Table_141127800
{
    unsigned long long nBucketCount;        // 0x00
    Node_141127800** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    char unk0x18[0x10];

    __forceinline ~Table_141127800() { Member_140079D20((D2BucketTable*)this); }
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table.
struct Iterator_141127800
{
    Node_141127800* pNode;
    Node_141127800** ppBucket;
    Node_141127800** ppEnd;

    __forceinline Iterator_141127800(Node_141127800* p, Node_141127800** ppFirst, Node_141127800** ppLast) : pNode(p), ppBucket(ppFirst), ppEnd(ppLast) {}

    __forceinline void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                return;
        }
    }
    __forceinline void Next()
    {
        if (Node_141127800* pNext = pNode->pNext)
        {
            pNode = pNext;
            return;
        }
        pNode = nullptr;
        SkipEmpty();
    }
};

struct Map_141127800 : Table_141127800
{
    Function_141127800 tHash;               // 0x28

    __forceinline void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                Node_141127800* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node_141127800* pNext = pNode->pNext;
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }

    ~Map_141127800();
};

// Frees every value the map owns, then the map itself.
// 0x0000000141127800
Map_141127800::~Map_141127800()
{
    if (ppBuckets)
    {
        Iterator_141127800 it(*ppBuckets, ppBuckets, ppBuckets + nBucketCount);
        if (it.pNode <= (Node_141127800*)0)
            it.SkipEmpty();
        for (; it.pNode; it.Next())
        {
            Value_141127800* pValue = it.pNode->pValue;
            if (pValue)
            {
                pValue->~Value_141127800();
                GetAllocator()->Free(pValue);
            }
        }
    }
    Clear();
}
