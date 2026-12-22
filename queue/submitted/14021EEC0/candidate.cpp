struct Value_14021EEC0
{
    char unk0x00[0x18];
    int nState;                             // 0x18
    char unk0x1C[0x4A - 0x1C];
    bool bActive;                           // 0x4A
};

struct Node_14021EEC0
{
    Node_14021EEC0* pNext;                  // 0x00
    void* pKey;                             // 0x08
    Value_14021EEC0* pValue;                // 0x10
};

struct Table_14021EEC0
{
    char unk0x000[0x40];
    unsigned long long nBucketCount;        // 0x040
    Node_14021EEC0** ppBuckets;             // 0x048
    char unk0x050[0x1C8 - 0x50];
};

struct Iterator_14021EEC0
{
    Node_14021EEC0* pNode;
    Node_14021EEC0** ppBucket;
    Node_14021EEC0** ppEnd;

    Iterator_14021EEC0(Node_14021EEC0** ppBegin, Node_14021EEC0** ppEndIn)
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
// 0x000000014021EEC0
bool sub_000000014021EEC0(Table_14021EEC0* pTables, unsigned int nTable)
{
    struct { Table_14021EEC0* v; } t = {pTables + nTable};
    Table_14021EEC0*& pTable = t.v;
    Table_14021EEC0& tTable = *pTable;
    if (!tTable.ppBuckets)
        return false;
    for (Iterator_14021EEC0 it(tTable.ppBuckets, tTable.ppBuckets + tTable.nBucketCount); it.pNode; it.Next())
    {
        const Value_14021EEC0* pValue = it.pNode->pValue;
        if (pValue->nState == 2 && pValue->bActive)
            return true;
    }
    return false;
}
