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
DamageAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the engine allocator seen through its vtable as a plain struct of function pointers

struct Descriptor_1414E3740;

struct Key_1414E3350
{
    const char* pName;                  // 0x00
    unsigned long long nNameLength;     // 0x08
    char aPad10[0x18];                  // 0x10
    Descriptor_1414E3740** ppType;      // 0x28
    char aPad30[0x08];                  // 0x30
    int nKind;                          // 0x38
};

struct Value_1414E3200
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
};

struct Node_1414E3350
{
    Node_1414E3350* pNext;              // 0x00
    Key_1414E3350 tKey;                 // 0x08
    char aPad44[0x40];
    Value_1414E3200 tValue;             // 0x88
};

struct Set_1414E3810
{
    unsigned long long nBucketCount;    // 0x00
    Node_1414E3350** ppBuckets;         // 0x08
    unsigned long long nSize;           // 0x10
    float fMaxLoadFactor;               // 0x18
};

unsigned long long sub_00000001414FB3E0(const Key_1414E3350* pKey);   // 0x00000001414FB3E0
Node_1414E3350** sub_00000001414E3740(unsigned long long nBucket, Node_1414E3350** ppBucket, const Key_1414E3350* pKey);   // 0x00000001414E3740
void sub_00000001414E3810(Set_1414E3810* pMap, unsigned long long nRequested);   // 0x00000001414E3810
void* sub_000000014133F750(void* pThis, const void* pOther);   // 0x000000014133F750

inline void* Alloc(unsigned long long n, unsigned long long a) { DamageAllocator* pAllocator = sub_0000000140BB4BD0(); void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc; return pfAlloc(pAllocator, n, a); }
inline Node_1414E3350* NewNode(Node_1414E3350* pNext, const Key_1414E3350* pKey) { void* pNull = nullptr; DamageAllocator* pAllocator = sub_0000000140BB4BD0(); void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc; Node_1414E3350* pNode = static_cast<Node_1414E3350*>(pfAlloc(pAllocator, sizeof(Node_1414E3350), 16)); pNode->pNext = pNext; sub_000000014133F750(&pNode->tKey, pKey); pNode->tValue.p00 = (decltype(pNode->tValue.p00))pNull; pNode->tValue.p08 = (decltype(pNode->tValue.p08))pNull; return pNode; }
inline float Load(const Set_1414E3810* p) { return (float)p->nSize / (float)p->nBucketCount; }

// 0x00000001414E3200
Value_1414E3200* sub_00000001414E3200(Set_1414E3810* pMap, const Key_1414E3350* pKey)
{
    if (!pMap->ppBuckets) sub_00000001414E3810(pMap, pMap->nBucketCount);
    const unsigned long long nHash = sub_00000001414FB3E0(pKey); const unsigned long long nBucket = nHash & (pMap->nBucketCount - 1); Node_1414E3350*& pHead = pMap->ppBuckets[nBucket]; Node_1414E3350** ppBucket = &pHead; Node_1414E3350** ppLink = sub_00000001414E3740(0, ppBucket, pKey); Node_1414E3350* pNode = *ppLink; if (!pNode) { Node_1414E3350* pNew = NewNode(*ppBucket, pKey); *ppBucket = pNew; ++pMap->nSize; if ((float)pMap->nSize / (float)pMap->nBucketCount > pMap->fMaxLoadFactor) sub_00000001414E3810(pMap, pMap->nBucketCount + pMap->nBucketCount); pNode = pNew; } return &pNode->tValue;
}
