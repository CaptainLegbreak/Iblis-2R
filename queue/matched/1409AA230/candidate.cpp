// Destructor of a table of nine keyed slots: each slot's owned object is destroyed and returned to the owner's
// allocator, and every node of the slot's hash chains is torn down and freed; then the trailing array and the
// slots themselves are destroyed.
#include "D2R/Allocator.h"

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

struct D2BucketNode { D2BucketNode* pNext; };
struct D2BucketTable { unsigned long long nBucketCount; D2BucketNode** pBuckets; };
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120

struct Object_1409AA230
{
    virtual void Destroy(int nFlags);
};

struct Node_1409AA230
{
    Node_1409AA230* pNext;              // 0x000
    char pad008[0x1D0];
    D2BucketTable tTable;               // 0x1D8
};

struct Hash_1409AA230
{
    unsigned long long nBucketCount;    // 0x00
    Node_1409AA230** ppBuckets;         // 0x08
    unsigned long long nCount;          // 0x10

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long j = 0; j < nBucketCount; ++j)
            {
                Node_1409AA230* pNode = ppBuckets[j];
                while (pNode)
                {
                    Node_1409AA230* pNext = pNode->pNext;
                    Member_14006EFD0(&pNode->tTable);
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[j] = nullptr;
            }
        }
        nCount = 0;
    }
};

struct Slot_1409AA230
{
    char pad00[0x08];
    Object_1409AA230* pObject;          // 0x08
    Hash_1409AA230 tHash;               // 0x10
    char pad28[0x08];

    ~Slot_1409AA230();                  // 0x00000001409AA220
};

struct Array_1409AA230
{
    void* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;

    ~Array_1409AA230()
    {
        if (!bNotOwned)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct Object_1402D97C0
{
    virtual ~Object_1402D97C0() {}
};

struct Table_1409AA230 : Object_1402D97C0
{
    char pad008[0x08];
    IAllocator_415AEB00* pAllocator;    // 0x010
    char pad018[0xA8];
    Slot_1409AA230 aSlots[9];           // 0x0C0
    Array_1409AA230 tArray;             // 0x270

    ~Table_1409AA230();
};

// 0x00000001409AA230
__declspec(noinline) Table_1409AA230::~Table_1409AA230()
{
    for (int i = 0; i < 9; ++i)
    {
        Slot_1409AA230& tSlot = aSlots[i];
        Object_1409AA230* pObject = tSlot.pObject;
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
