extern const int g_0000000141571380[128];   // 0x0000000141571380
extern const int g_0000000141571580[128];   // 0x0000000141571580

struct Node_1402B3E40
{
    unsigned short nKeyA;           // 0x00
    unsigned short nKeyB;           // 0x02
    short nOrder;                   // 0x04
    char _unk0x06[0x52];
    Node_1402B3E40* pHashNext;      // 0x58
    Node_1402B3E40* pNext;          // 0x60
};

struct Table_1402B3E40
{
    Node_1402B3E40* aBuckets[256];  // 0x000
    Node_1402B3E40* pFirst;         // 0x800
};

// Adds pNode to its hash bucket and to the list kept sorted by nOrder.
// 0x00000001402B3E40
void sub_00000001402B3E40(Table_1402B3E40* pTable, Node_1402B3E40* pNode)
{
    Node_1402B3E40* pCurrent = pTable->pFirst;
    Node_1402B3E40* pPrevious = nullptr;
    unsigned int nHash = (g_0000000141571380[pNode->nKeyB & 0x7F] + g_0000000141571580[pNode->nKeyA & 0x7F]) & 0x7F;
    pNode->pHashNext = pTable->aBuckets[nHash];
    pTable->aBuckets[nHash] = pNode;

    short nOrder = pNode->nOrder;
    while (pCurrent && pCurrent->nOrder < nOrder)
    {
        pPrevious = pCurrent;
        pCurrent = pCurrent->pNext;
    }

    if (pPrevious)
    {
        pPrevious->pNext = pNode;
        pNode->pNext = pCurrent;
    }
    else
    {
        pNode->pNext = pTable->pFirst;
        pTable->pFirst = pNode;
    }
}
