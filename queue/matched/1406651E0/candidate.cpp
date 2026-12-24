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
struct Owned_1406651E0
{
    unsigned long long nFirst;

    ~Owned_1406651E0()
    {
        sub_00000001405F4490((char*)this);
    }
};

// Owns one object: destroys it and returns its memory to the default allocator.
struct OwnedPtr_1406651E0
{
    Owned_1406651E0* pObject;

    ~OwnedPtr_1406651E0()
    {
        Owned_1406651E0* pOwned = pObject;
        if (pOwned)
        {
            pOwned->~Owned_1406651E0();
            GetAllocator()->Free(pOwned);
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_1406651E0
{
    Node_1406651E0* pNext;   // 0x00
    char aPad08[0x8];
    OwnedPtr_1406651E0 tOwned;   // 0x10
};

// A chained hash table: its bucket count and bucket array.
struct Map_1406651E0
{
    unsigned long long nBuckets;   // 0x00
    Node_1406651E0** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x00000001406651E0
void sub_00000001406651E0(Map_1406651E0* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_1406651E0* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_1406651E0* pNext = pNode->pNext;
                pNode->~Node_1406651E0();
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140B3AC60()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
