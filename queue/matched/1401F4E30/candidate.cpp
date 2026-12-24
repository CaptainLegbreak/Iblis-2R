struct ListNode;
void sub_00000001401F5700(ListNode* pNode);   // 0x00000001401F5700
void sub_00000001401F5180(ListNode* pNode);   // 0x00000001401F5180

struct Bucket_1401F4E30
{
    char aData[0x18];
};

struct Object
{
    unsigned int nCount;                    // 0x00
    char _unk0x04[0x4];
    Bucket_1401F4E30* pData;                // 0x08
};

void sub_00000001401F5B00(Object*object);   // 0x00000001401F5B00

extern char g_0000000141637240[];   // 0x0000000141637240

struct Table_1401F4E30
{
    const void* pVtbl;                      // 0x00
    char tList[0x18];                       // 0x08
    int nCount;                             // 0x20
    char _unk0x24[0x4];
    Object tBuckets;         // 0x28
};

// Destructor: clears the main list and each bucket's list, frees the buckets, then unlinks the main list.
// 0x00000001401F4E30
void sub_00000001401F4E30(Table_1401F4E30* pThis)
{
    pThis->pVtbl = g_0000000141637240;
    pThis->nCount = 0;
    sub_00000001401F5700((ListNode*)pThis->tList);
    for (unsigned int i = 0; i < pThis->tBuckets.nCount; ++i)
        sub_00000001401F5700((ListNode*)&pThis->tBuckets.pData[i]);
    sub_00000001401F5B00(&pThis->tBuckets);
    sub_00000001401F5180((ListNode*)pThis->tList);
}
