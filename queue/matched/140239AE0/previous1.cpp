struct ListNode;
void sub_000000014023A3B0(ListNode* pNode);   // 0x000000014023A3B0
void sub_0000000140239E30(ListNode* pNode);   // 0x0000000140239E30

struct Bucket_140239AE0
{
    char aData[0x18];
};

struct BucketArray_140239AE0
{
    unsigned int nCount;                    // 0x00
    char _unk0x04[0x4];
    Bucket_140239AE0* pData;                // 0x08
};

void sub_000000014023A7B0(BucketArray_140239AE0* pArray);   // 0x000000014023A7B0

extern char g_0000000141723478[];   // 0x0000000141723478

struct Table_140239AE0
{
    const void* pVtbl;                      // 0x00
    char tList[0x18];                       // 0x08
    int nCount;                             // 0x20
    char _unk0x24[0x4];
    BucketArray_140239AE0 tBuckets;         // 0x28
};

// Destructor: clears the main list and each bucket's list, frees the buckets, then unlinks the main list.
// 0x0000000140239AE0
void sub_0000000140239AE0(Table_140239AE0* pThis)
{
    pThis->pVtbl = g_0000000141723478;
    pThis->nCount = 0;
    sub_000000014023A3B0((ListNode*)pThis->tList);
    for (unsigned int i = 0; i < pThis->tBuckets.nCount; ++i)
        sub_000000014023A3B0((ListNode*)&pThis->tBuckets.pData[i]);
    sub_000000014023A7B0(&pThis->tBuckets);
    sub_0000000140239E30((ListNode*)pThis->tList);
}
