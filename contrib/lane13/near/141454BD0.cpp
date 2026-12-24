// operator[] of the chained hash map keyed by a message: finds the key's node or adds one with an empty value, growing
// the table when the load factor is passed.
struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};
DamageAllocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the engine allocator seen through its vtable as a plain struct of function pointers

struct Descriptor_141455110;

struct Key_141454D20
{
    const char* pName;                  // 0x00
    unsigned long long nNameLength;     // 0x08
    char aPad10[0x18];                  // 0x10
    Descriptor_141455110** ppType;      // 0x28
    char aPad30[0x08];                  // 0x30
    int nKind;                          // 0x38
};

struct Value_141454BD0
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
};

struct Node_141454D20
{
    Node_141454D20* pNext;              // 0x00
    Key_141454D20 tKey;                 // 0x08
    char aPad44[0x40];
    Value_141454BD0 tValue;             // 0x88
};

struct Set_1414551E0
{
    unsigned long long nBucketCount;    // 0x00
    Node_141454D20** ppBuckets;         // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoadFactor;               // 0x18
};

unsigned long long sub_000000014146CDB0(const Key_141454D20* pKey);   // 0x000000014146CDB0
Node_141454D20** sub_0000000141455110(unsigned long long nBucket, Node_141454D20** ppBucket, const Key_141454D20* pKey);   // 0x0000000141455110
void sub_00000001414551E0(Set_1414551E0* pMap, unsigned long long nRequested);   // 0x00000001414551E0
void* sub_00000001412B8C90(void* pThis, const void* pOther);   // 0x00000001412B8C90

inline void* Alloc(unsigned long long n, unsigned long long a) { DamageAllocator* pAllocator = sub_0000000140B3AC60(); void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc; return pfAlloc(pAllocator, n, a); }
inline Node_141454D20* NewNode(Node_141454D20* pNext, const Key_141454D20* pKey) { void* pNull = nullptr; DamageAllocator* pAllocator = sub_0000000140B3AC60(); void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc; Node_141454D20* pNode = static_cast<Node_141454D20*>(pfAlloc(pAllocator, sizeof(Node_141454D20), 16)); pNode->pNext = pNext; sub_00000001412B8C90(&pNode->tKey, pKey); pNode->tValue.p00 = (decltype(pNode->tValue.p00))pNull; pNode->tValue.p08 = (decltype(pNode->tValue.p08))pNull; return pNode; }
inline float Load(const Set_1414551E0* p) { return (float)p->nSize / (float)p->nBucketCount; }

// 0x0000000141454BD0
Value_141454BD0* sub_0000000141454BD0(Set_1414551E0* pMap, const Key_141454D20* pKey)
{
    if (!pMap->ppBuckets) sub_00000001414551E0(pMap, pMap->nBucketCount);
    const unsigned long long nHash = sub_000000014146CDB0(pKey); const unsigned long long nBucket = nHash & (pMap->nBucketCount - 1); Node_141454D20*& pHead = pMap->ppBuckets[nBucket]; Node_141454D20** ppBucket = &pHead; Node_141454D20** ppLink = sub_0000000141455110(0, ppBucket, pKey); Node_141454D20* pNode = *ppLink; if (!pNode) { Node_141454D20* pNew = NewNode(*ppBucket, pKey); *ppBucket = pNew; ++pMap->nSize; if ((float)pMap->nSize / (float)pMap->nBucketCount > pMap->fMaxLoadFactor) sub_00000001414551E0(pMap, pMap->nBucketCount + pMap->nBucketCount); pNode = pNew; } return &pNode->tValue;
}
