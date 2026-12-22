// Destructor of a table of nine keyed slots: each slot's owned object is destroyed and returned to the owner's
// allocator, and every node of the slot's hash chains is torn down and freed; then the trailing array and the
// slots themselves are destroyed.
#include "D2R/Allocator.h"

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct D2BucketNode { D2BucketNode* pNext; };
struct D2BucketTable { unsigned long long nBucketCount; D2BucketNode** pBuckets; };
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30

struct Object_140A1CE40
{
    virtual void Destroy(int nFlags);
};

struct Node_140A1CE40
{
    Node_140A1CE40* pNext;              // 0x000
    char pad008[0x1D0];
    D2BucketTable tTable;               // 0x1D8
};

struct Hash_140A1CE40
{
    unsigned long long nBucketCount;    // 0x00
    Node_140A1CE40** ppBuckets;         // 0x08
    unsigned long long nCount;          // 0x10

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long j = 0; j < nBucketCount; ++j)
            {
                Node_140A1CE40* pNode = ppBuckets[j];
                while (pNode)
                {
                    Node_140A1CE40* pNext = pNode->pNext;
                    Member_140079D20(&pNode->tTable);
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[j] = nullptr;
            }
        }
        nCount = 0;
    }
};

struct Slot_140A1CE40
{
    char pad00[0x08];
    Object_140A1CE40* pObject;          // 0x08
    Hash_140A1CE40 tHash;               // 0x10
    char pad28[0x08];

    ~Slot_140A1CE40();                  // 0x0000000140A1CE30
};

struct Array_140A1CE40
{
    void* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;

    ~Array_140A1CE40()
    {
        if (!bNotOwned)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct Object_140322CB0
{
    virtual ~Object_140322CB0() {}
};

struct Table_140A1CE40 : Object_140322CB0
{
    char pad008[0x08];
    IAllocator_415AEB00* pAllocator;    // 0x010
    char pad018[0xA8];
    Slot_140A1CE40 aSlots[9];           // 0x0C0
    Array_140A1CE40 tArray;             // 0x270

    ~Table_140A1CE40();
};

// 0x0000000140A1CE40
__declspec(noinline) Table_140A1CE40::~Table_140A1CE40()
{
    for (int i = 0; i < 9; ++i)
    {
        Slot_140A1CE40& tSlot = aSlots[i];
        Object_140A1CE40* pObject = tSlot.pObject;
        IAllocator_415AEB00* pAlloc = pAllocator;
        if (pObject)
        {
            pObject->Destroy(0);
            pAlloc->Free(pObject);
        }
        tSlot.pObject = nullptr;
        tSlot.tHash.Clear();
    }
}
