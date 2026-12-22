// Finds the 16-byte value stored under a 64-bit key in a chained hash map (fmix64 hash), inserting a zeroed value
// at the head of its bucket when the key is missing; the bucket table is made on first use.
struct IAllocator_415AEB00;
struct IAllocatorVtbl_14057C7E0
{
    void* pSlot0;
    void* (*Allocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
struct IAllocator_415AEB00 { IAllocatorVtbl_14057C7E0* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_000000014098D230_Object;
void sub_00000001400F9220(sub_000000014098D230_Object* pObject, unsigned long long nValue);   // 0x00000001400F9220

struct Hash_14057E9E0;
bool sub_000000014057E9E0(Hash_14057E9E0* pHash);   // 0x000000014057E9E0

struct Value_14057C7E0
{
    unsigned long long nA;
    unsigned long long nB;
};

struct Node_14057C7E0
{
    Node_14057C7E0* pNext;              // 0x00
    unsigned long long nKey;            // 0x08
    Value_14057C7E0 tValue;             // 0x10
};

struct Map_14057C7E0
{
    unsigned long long nBuckets;        // 0x00
    Node_14057C7E0** ppBuckets;         // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoad;                     // 0x18

    Value_14057C7E0* Get(const unsigned long long& nKey);
};

inline unsigned long long Hash_14057C7E0(unsigned long long n)
{
    n ^= n >> 33;
    n *= 0xff51afd7ed558ccdull;
    n ^= n >> 33;
    n *= 0xc4ceb9fe1a85ec53ull;
    n ^= n >> 33;
    return n;
}

// 0x000000014057C7E0
Value_14057C7E0* Map_14057C7E0::Get(const unsigned long long& nKey)
{
    if (!ppBuckets)
        sub_00000001400F9220((sub_000000014098D230_Object*)this, nBuckets);
    Node_14057C7E0** ppSlot = &ppBuckets[Hash_14057C7E0(nKey) & (nBuckets - 1)];
    Node_14057C7E0** ppLink = ppSlot;
    for (Node_14057C7E0* p = *ppLink; p && nKey != p->nKey; p = p->pNext)
        ppLink = &p->pNext;
    Node_14057C7E0* pNode = *ppLink;
    if (!pNode)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Allocate;
        pNode = (Node_14057C7E0*)pfnAllocate(pAllocator, sizeof(Node_14057C7E0), 16);
        pNode->pNext = *ppSlot;
        pNode->nKey = nKey;
        pNode->tValue.nA = 0;
        pNode->tValue.nB = 0;
        *ppSlot = pNode;
        ++nSize;
        sub_000000014057E9E0((Hash_14057E9E0*)this);
    }
    return &pNode->tValue;
}
