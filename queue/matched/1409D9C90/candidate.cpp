[[noreturn]] void sub_000000014156F810(void* pEnv, int nValue);   // 0x000000014156F810
// iblis: differs the error jump (longjmp) never returns; the definition does not say so

struct Node_1409D9C90
{
    int nKey;                           // 0x00
    int nSecond;                        // 0x04
    int nFirst;                         // 0x08
    Node_1409D9C90* pNext;              // 0x10
};

struct Table_1409D9C90
{
    char aJmpBuf[0x100];                // 0x000 (the error jump buffer)
    int nKey;                           // 0x100
    int nIndex;                         // 0x104
    char _unk0x108[0x8];
    int nBase;                          // 0x110
    char _unk0x114[0x4];
    int nFirst;                         // 0x118
    int nSecond;                        // 0x11C
    char _unk0x120[0x8];
    Node_1409D9C90** ppBuckets;         // 0x128
    Node_1409D9C90* pPool;              // 0x130
    long long nPoolSize;                // 0x138
    long long nPoolUsed;                // 0x140
};

// Adds the current amounts to the bucket's node for the current key, inserting a node in key order when there is none.
// 0x00000001409D9C90
void sub_00000001409D9C90(Table_1409D9C90* pTable)
{
    int nKey = pTable->nKey;
    Node_1409D9C90** ppLink = &pTable->ppBuckets[pTable->nIndex - pTable->nBase];
    for (Node_1409D9C90* pNode = *ppLink; pNode; pNode = *ppLink)
    {
        if (pNode->nKey > nKey)
            break;
        if (pNode->nKey == nKey)
        {
            pNode->nFirst += pTable->nFirst;
            pNode->nSecond += pTable->nSecond;
            return;
        }
        ppLink = &pNode->pNext;
    }
    if (pTable->nPoolUsed >= pTable->nPoolSize)
        sub_000000014156F810(pTable, 1);
    Node_1409D9C90* pNew = &pTable->pPool[pTable->nPoolUsed++];
    pNew->nKey = nKey;
    pNew->nFirst = pTable->nFirst;
    pNew->nSecond = pTable->nSecond;
    pNew->pNext = *ppLink;
    *ppLink = pNew;
}
