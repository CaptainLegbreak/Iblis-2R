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

void sub_00000001405F4490(char* pThis);   // 0x00000001405F4490
// iblis: differs only the object is passed here; other units guess three more parameters

// The object a node owns; its destructor is out of line.
struct Owned_140663F70
{
    unsigned long long nFirst;

    ~Owned_140663F70()
    {
        sub_00000001405F4490((char*)this);
    }
};

// Owns one object: destroys it and returns its memory to the default allocator.
struct OwnedPtr_140663F70
{
    Owned_140663F70* pObject;

    ~OwnedPtr_140663F70()
    {
        Owned_140663F70* pOwned = pObject;
        if (pOwned)
        {
            pOwned->~Owned_140663F70();
            GetAllocator()->Free(pOwned);
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_140663F70
{
    Node_140663F70* pNext;                  // 0x00
    int* pnUsed;                            // 0x08
    OwnedPtr_140663F70 tOwned;              // 0x10
};

// Walks the table: the node, its bucket and the end of the bucket table.
struct Iterator_140663F70
{
    Node_140663F70* pNode;
    Node_140663F70** ppBucket;
    Node_140663F70** ppEnd;

    __forceinline void SkipEmpty()
    {
        Node_140663F70* p = nullptr;
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            p = *ppBucket;
            if (p)
                break;
        }
        pNode = p;
    }
    __forceinline void SkipIfNull()
    {
        if (!pNode)
            SkipEmpty();
    }
    __forceinline Iterator_140663F70(Node_140663F70** ppFirst, Node_140663F70** ppLast) : pNode(*ppFirst), ppBucket(ppFirst), ppEnd(ppLast)
    {
        if (!pNode)
            SkipEmpty();
    }
    __forceinline void Next()
    {
        Node_140663F70* p = pNode->pNext;
        pNode = p;
        if (!p)
            SkipEmpty();
    }
};

// A chained hash table: its bucket count, bucket array and number of entries.
struct Map_140663F70
{
    unsigned long long nBuckets;            // 0x00
    Node_140663F70** ppBuckets;             // 0x08
    unsigned long long nEntries;            // 0x10

    __forceinline void Clear()
    {
        if (ppBuckets != nullptr)
        {
            for (unsigned long long nBucket = 0; nBucket < nBuckets; ++nBucket)
            {
                for (Node_140663F70* pNode = ppBuckets[nBucket]; pNode != nullptr; )
                {
                    Node_140663F70* pNext = pNode->pNext;
                    pNode->~Node_140663F70();
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[nBucket] = nullptr;
            }
        }
        nEntries = 0;
    }
};

struct Owner_140663960;
void sub_0000000140663960(Owner_140663960* pThis);   // 0x0000000140663960

struct Page_140663F70
{
    unsigned long long n00;                 // 0x00
    unsigned char aBody[0x2638];            // 0x08

    __forceinline ~Page_140663F70() { sub_0000000140663960((Owner_140663960*)aBody); }
};
struct Pages_140663F70
{
    Page_140663F70* pData;                  // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline void Clear()
    {
        for (Page_140663F70 *p = pData, *pEnd = pData + nSize; p != pEnd; ++p)
            p->~Page_140663F70();
        nSize = 0;
    }
};

extern Map_140663F70 g_141999F90;   // 0x0000000141999F90
extern Pages_140663F70 g_000000014199A0A0;   // 0x000000014199A0A0

// Marks every entry's page as unused, then empties the table and the pages.
// 0x0000000140663F70
void sub_0000000140663F70()
{
    if (g_141999F90.ppBuckets)
    {
        for (Iterator_140663F70 it(g_141999F90.ppBuckets, g_141999F90.ppBuckets + g_141999F90.nBuckets); it.pNode; it.Next())
            *it.pNode->pnUsed = 0;
    }
    g_141999F90.Clear();
    g_000000014199A0A0.Clear();
}
