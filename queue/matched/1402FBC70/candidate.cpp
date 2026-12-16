extern const int g_00000001416431F0[128];   // 0x00000001416431F0
extern const int g_00000001416433F0[128];   // 0x00000001416433F0

struct Node_1402FBC70
{
    unsigned short nKeyA;           // 0x00
    unsigned short nKeyB;           // 0x02
    short nOrder;                   // 0x04
    char _unk0x06[0x52];
    Node_1402FBC70* pHashNext;      // 0x58
    Node_1402FBC70* pNext;          // 0x60
};

struct Table_1402FBC70
{
    Node_1402FBC70* aBuckets[256];  // 0x000
    Node_1402FBC70* pFirst;         // 0x800
};

// Adds pNode to its hash bucket and to the list kept sorted by nOrder.
// 0x00000001402FBC70
void sub_00000001402FBC70(Table_1402FBC70* pTable, Node_1402FBC70* pNode)
{
    Node_1402FBC70* pCurrent = pTable->pFirst;
    Node_1402FBC70* pPrevious = nullptr;
    unsigned int nHash = (g_00000001416431F0[pNode->nKeyB & 0x7F] + g_00000001416433F0[pNode->nKeyA & 0x7F]) & 0x7F;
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
