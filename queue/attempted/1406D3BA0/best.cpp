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

void sub_0000000140663DD0(char* pThis);   // 0x0000000140663DD0
// iblis: differs only the object is passed here; other units guess three more parameters

// The object a node owns; its destructor is out of line.
struct Owned_1406D3BA0
{
    unsigned long long nFirst;

    ~Owned_1406D3BA0()
    {
        sub_0000000140663DD0((char*)this);
    }
};

// Owns one object: destroys it and returns its memory to the default allocator.
struct OwnedPtr_1406D3BA0
{
    Owned_1406D3BA0* pObject;

    ~OwnedPtr_1406D3BA0()
    {
        Owned_1406D3BA0* pOwned = pObject;
        if (pOwned)
        {
            pOwned->~Owned_1406D3BA0();
            GetAllocator()->Free(pOwned);
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_1406D3BA0
{
    Node_1406D3BA0* pNext;                  // 0x00
    int* pnUsed;                            // 0x08
    OwnedPtr_1406D3BA0 tOwned;              // 0x10
};

// Walks the table: the node, its bucket and the end of the bucket table.
struct Iterator_1406D3BA0
{
    Node_1406D3BA0* pNode;
    Node_1406D3BA0** ppBucket;
    Node_1406D3BA0** ppEnd;

    __forceinline void SkipEmpty()
    {
        Node_1406D3BA0* p = nullptr;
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
    __forceinline Iterator_1406D3BA0(Node_1406D3BA0** ppFirst, Node_1406D3BA0** ppLast) : pNode(*ppFirst), ppBucket(ppFirst), ppEnd(ppLast)
    {
        if (!pNode)
            SkipEmpty();
    }
    __forceinline void Next()
    {
        Node_1406D3BA0* p = pNode->pNext;
        pNode = p;
        if (!p)
            SkipEmpty();
    }
};

// A chained hash table: its bucket count, bucket array and number of entries.
struct Map_1406D3BA0
{
    unsigned long long nBuckets;            // 0x00
    Node_1406D3BA0** ppBuckets;             // 0x08
    unsigned long long nEntries;            // 0x10

    __forceinline void Clear()
    {
        if (ppBuckets != nullptr)
        {
            for (unsigned long long nBucket = 0; nBucket < nBuckets; ++nBucket)
            {
                for (Node_1406D3BA0* pNode = ppBuckets[nBucket]; pNode != nullptr; )
                {
                    Node_1406D3BA0* pNext = pNode->pNext;
                    pNode->~Node_1406D3BA0();
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[nBucket] = nullptr;
            }
        }
        nEntries = 0;
    }
};

struct Owner_1406D36E0;
void sub_00000001406D36E0(Owner_1406D36E0* pThis);   // 0x00000001406D36E0

struct Page_1406D3BA0
{
    unsigned long long n00;                 // 0x00
    unsigned char aBody[0x2638];            // 0x08

    __forceinline ~Page_1406D3BA0() { sub_00000001406D36E0((Owner_1406D36E0*)aBody); }
};
struct Pages_1406D3BA0
{
    Page_1406D3BA0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline void Clear()
    {
        for (Page_1406D3BA0 *p = pData, *pEnd = pData + nSize; p != pEnd; ++p)
            p->~Page_1406D3BA0();
        nSize = 0;
    }
};

extern Map_1406D3BA0 g_141A89190;   // 0x0000000141A89190
extern Pages_1406D3BA0 g_0000000141A892C0;   // 0x0000000141A892C0

// Marks every entry's page as unused, then empties the table and the pages.
// 0x00000001406D3BA0
void sub_00000001406D3BA0()
{
    if (g_141A89190.ppBuckets)
    {
        for (Iterator_1406D3BA0 it(g_141A89190.ppBuckets, g_141A89190.ppBuckets + g_141A89190.nBuckets); it.pNode; it.Next())
            *it.pNode->pnUsed = 0;
    }
    g_141A89190.Clear();
    g_0000000141A892C0.Clear();
}
