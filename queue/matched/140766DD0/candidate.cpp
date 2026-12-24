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

struct DynArray;
struct Array_1407670E0;
void sub_000000014005CC40(DynArray* pArray);   // 0x000000014005CC40
void sub_00000001407670E0(Array_1407670E0* pArray);   // 0x00000001407670E0

// The object a node owns: two arrays, the second at 0x18.
struct Owned_140766DD0
{
    unsigned char abFirst[0x18];   // 0x00
    unsigned char abSecond[0x18];  // 0x18

    ~Owned_140766DD0()
    {
        sub_000000014005CC40((DynArray*)abSecond);
        sub_00000001407670E0((Array_1407670E0*)abFirst);
    }
};

// Owns one object: destroys it and returns its memory to the default allocator.
struct OwnedPtr_140766DD0
{
    Owned_140766DD0* pObject;

    ~OwnedPtr_140766DD0()
    {
        Owned_140766DD0* pOwned = pObject;
        if (pOwned)
        {
            pOwned->~Owned_140766DD0();
            GetAllocator()->Free(pOwned);
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_140766DD0
{
    Node_140766DD0* pNext;   // 0x00
    char aPad08[0x8];
    OwnedPtr_140766DD0 tOwned;   // 0x10
};

// A chained hash table: its bucket count and bucket array.
struct Map_140766DD0
{
    unsigned long long nBuckets;   // 0x00
    Node_140766DD0** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x0000000140766DD0
void sub_0000000140766DD0(Map_140766DD0* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_140766DD0* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_140766DD0* pNext = pNode->pNext;
                pNode->~Node_140766DD0();
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140B3AC60()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
