// Releases the sound handle of every entry in the table that is not already released, then clears the table.
struct Interface
{
    virtual void Destroy(unsigned);
    virtual void Slot1();
    virtual void Stop();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Release(int nHandle);
};
extern Interface* g_0000000141EBC390; // 0x0000000141EBC390
struct Entry_1410EA3B0
{
    char aUnk00[0x50];
    int nHandle;                            // 0x50
    char aUnk54[0x9C];
    bool bReleased;                         // 0xF0
};
struct Node_1410EA3B0
{
    Node_1410EA3B0* pNext;                  // 0x00
    char aUnk08[0x8];
    Entry_1410EA3B0* pEntry;                // 0x10
};
struct Table_1410EA3B0
{
    char aUnk00[0x28];
    unsigned long long nBuckets;            // 0x28
    Node_1410EA3B0** ppBuckets;             // 0x30
};
void sub_00000001410EA480(Table_1410EA3B0* pTable);   // 0x00000001410EA480
struct Iterator_1410EA3B0
{
    Node_1410EA3B0* pNode;
    Node_1410EA3B0** ppBucket;
    Node_1410EA3B0** ppEnd;

    void SkipEmpty()
    {
        if (!pNode)
        {
            for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
            }
        }
    }
    void Next()
    {
        pNode = pNode->pNext;
        SkipEmpty();
    }
};
// 0x00000001410EA3B0
void sub_00000001410EA3B0(Table_1410EA3B0* pThis)
{
    if (pThis->ppBuckets)
    {
        Iterator_1410EA3B0 it;
        it.ppBucket = pThis->ppBuckets;
        it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
        it.pNode = *it.ppBucket;
        it.SkipEmpty();
        for (; it.pNode; it.Next())
        {
            Entry_1410EA3B0* pEntry = it.pNode->pEntry;
            if (!pEntry->bReleased && g_0000000141EBC390)
                g_0000000141EBC390->Release(pEntry->nHandle);
        }
    }
    sub_00000001410EA480(pThis);
}
