#include "D2R/Allocator.h"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Message_1411A2640;
void sub_00000001411A2640(Message_1411A2640* pMessage);   // 0x00000001411A2640
struct Member_1402D9CC0;
void sub_00000001402D9CC0(Member_1402D9CC0* pMember);   // 0x00000001402D9CC0

struct Head_1410A30D0
{
    char a[0x30];
    ~Head_1410A30D0() { sub_00000001411A2640((Message_1411A2640*)this); }
};
struct Tail_1410A30D0
{
    char a[0x08];
    ~Tail_1410A30D0() { sub_00000001402D9CC0((Member_1402D9CC0*)this); }
};
// The value the map owns, made with the default allocator.
struct Value_1410A30D0
{
    Head_1410A30D0 tHead;                   // 0x00
    Tail_1410A30D0 tTail;                   // 0x30
};

struct Held_14005FCE0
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
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A bound function: the held object sits inside, or on the heap when bit 0 is set.
struct Function_1410A30D0
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline ~Function_1410A30D0()
    {
        Held_14005FCE0* pHeld = tTagged.bHeap ? (Held_14005FCE0*)(tTagged.nValue & ~1ull) : (Held_14005FCE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120

struct Node_1410A30D0
{
    Node_1410A30D0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Value_1410A30D0* pValue;                // 0x10
};

struct Table_1410A30D0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1410A30D0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    char unk0x18[0x10];

    __forceinline ~Table_1410A30D0() { Member_14006EFD0((D2BucketTable*)this); }
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table.
struct Iterator_1410A30D0
{
    Node_1410A30D0* pNode;
    Node_1410A30D0** ppBucket;
    Node_1410A30D0** ppEnd;

    __forceinline Iterator_1410A30D0(Node_1410A30D0* p, Node_1410A30D0** ppFirst, Node_1410A30D0** ppLast) : pNode(p), ppBucket(ppFirst), ppEnd(ppLast) {}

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
        if (Node_1410A30D0* pNext = pNode->pNext)
        {
            pNode = pNext;
            return;
        }
        pNode = nullptr;
        SkipEmpty();
    }
};

struct Map_1410A30D0 : Table_1410A30D0
{
    Function_1410A30D0 tHash;               // 0x28

    __forceinline void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                Node_1410A30D0* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node_1410A30D0* pNext = pNode->pNext;
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }

    ~Map_1410A30D0();
};

// Frees every value the map owns, then the map itself.
// 0x00000001410A30D0
Map_1410A30D0::~Map_1410A30D0()
{
    if (ppBuckets)
    {
        Iterator_1410A30D0 it(*ppBuckets, ppBuckets, ppBuckets + nBucketCount);
        if (it.pNode <= (Node_1410A30D0*)0)
            it.SkipEmpty();
        for (; it.pNode; it.Next())
        {
            Value_1410A30D0* pValue = it.pNode->pValue;
            if (pValue)
            {
                pValue->~Value_1410A30D0();
                GetAllocator()->Free(pValue);
            }
        }
    }
    Clear();
}
