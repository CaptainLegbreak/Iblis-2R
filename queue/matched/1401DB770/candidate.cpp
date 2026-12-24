struct Value_1401DB770
{
    char unk0x00[0x18];
    int nState;                             // 0x18
    char unk0x1C[0x4A - 0x1C];
    bool bActive;                           // 0x4A
};

struct Node_1401DB770
{
    Node_1401DB770* pNext;                  // 0x00
    void* pKey;                             // 0x08
    Value_1401DB770* pValue;                // 0x10
};

struct Table_1401DB770
{
    char unk0x000[0x40];
    unsigned long long nBucketCount;        // 0x040
    Node_1401DB770** ppBuckets;             // 0x048
    char unk0x050[0x1C8 - 0x50];
};

struct Iterator_1401DB770
{
    Node_1401DB770* pNode;
    Node_1401DB770** ppBucket;
    Node_1401DB770** ppEnd;

    Iterator_1401DB770(Node_1401DB770** ppBegin, Node_1401DB770** ppEndIn)
        : pNode(*ppBegin), ppBucket(ppBegin), ppEnd(ppEndIn)
    {
        if ((unsigned long long)pNode <= 0)
            SkipEmpty();
    }

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                return;
        }
    }

    void Next()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

// Whether the table has an active value in state 2.
// 0x00000001401DB770
bool sub_00000001401DB770(Table_1401DB770* pTables, unsigned int nTable)
{
    struct { Table_1401DB770* v; } t = {pTables + nTable};
    Table_1401DB770*& pTable = t.v;
    Table_1401DB770& tTable = *pTable;
    if (!tTable.ppBuckets)
        return false;
    for (Iterator_1401DB770 it(tTable.ppBuckets, tTable.ppBuckets + tTable.nBucketCount); it.pNode; it.Next())
    {
        const Value_1401DB770* pValue = it.pNode->pValue;
        if (pValue->nState == 2 && pValue->bActive)
            return true;
    }
    return false;
}
