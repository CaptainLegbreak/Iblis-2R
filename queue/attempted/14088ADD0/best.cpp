// 0x000000014088ADD0  hash map copy constructor: copies the header, allocates the bucket array,
// then clones every node of each source bucket onto the front of the matching new bucket.

struct sub_000000014088ADD0_Allocator;
typedef void* (*sub_000000014088ADD0_AllocFn)(sub_000000014088ADD0_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_000000014088ADD0_AllocatorVtbl
{
    void* pfnSlot0;
    sub_000000014088ADD0_AllocFn pfnAlloc;   // 0x08
};
struct sub_000000014088ADD0_Allocator
{
    sub_000000014088ADD0_AllocatorVtbl* pVtbl;
};

struct sub_000000014088ADD0_Node
{
    sub_000000014088ADD0_Node* pNext;   // 0x00
    int nKey;                           // 0x08
    int nPad;                           // 0x0C
    char aValue[0x18];                  // 0x10
};

struct sub_000000014088ADD0_Map
{
    unsigned long long nBucketCount;          // 0x00
    sub_000000014088ADD0_Node** ppBuckets;    // 0x08
    void* pExtra;                             // 0x10
    int nFlags;                               // 0x18
};

sub_000000014088ADD0_Allocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_0000000140097090(sub_000000014088ADD0_Map* pMap, unsigned long long nBucketCount);   // 0x0000000140097090
void sub_00000001408B6F00(void* pDst, const void* pSrc);   // 0x00000001408B6F00

// 0x000000014088ADD0
sub_000000014088ADD0_Map* sub_000000014088ADD0(sub_000000014088ADD0_Map* pThis, const sub_000000014088ADD0_Map* pOther)
{
    unsigned long long nBucketCount = pOther->nBucketCount;
    pThis->nBucketCount = nBucketCount;
    pThis->pExtra = pOther->pExtra;
    pThis->ppBuckets = nullptr;
    pThis->nFlags = pOther->nFlags;
    sub_0000000140097090(pThis, nBucketCount);
    if (pOther->ppBuckets != nullptr)
    {
        for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
        {
            sub_000000014088ADD0_Node** ppBuckets = pThis->ppBuckets;
            for (const sub_000000014088ADD0_Node* pNode = pOther->ppBuckets[i]; pNode != nullptr; pNode = pNode->pNext)
            {
                sub_000000014088ADD0_Allocator* pAllocator = sub_0000000140BB4BD0();
                sub_000000014088ADD0_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
                sub_000000014088ADD0_Node* pNew = (sub_000000014088ADD0_Node*)pfnAlloc(pAllocator, sizeof(sub_000000014088ADD0_Node), 0x10);
                pNew->pNext = ppBuckets[i];
                pNew->nKey = pNode->nKey;
                sub_00000001408B6F00(pNew->aValue, pNode->aValue);
                ppBuckets[i] = pNew;
            }
        }
    }
    return pThis;
}
