// Removes a node from the LRU list and fills its slot with the last node, fixing the links and the map entry.
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Key_0000000140AF3110;
struct Table_0000000140AF3110;
int sub_0000000140AF3110(Table_0000000140AF3110* pTable, const Key_0000000140AF3110* pKey, unsigned int nBucket);   // 0x0000000140AF3110

#pragma pack(push, 1)
struct Key_140AF2DE0
{
    unsigned long long nId;                 // 0x00
    unsigned char nType;                    // 0x08
};
#pragma pack(pop)

#pragma pack(push, 4)

struct Node_140AF2DE0
{
    unsigned int nNext;                     // 0x00
    unsigned int nPrev;                     // 0x04
    Key_140AF2DE0 tKey;                     // 0x08
};

struct MapEntry_140AF2DE0
{
    Key_140AF2DE0 tKey;                     // 0x00
    int nValue;                             // 0x0C
};
#pragma pack(pop)

struct Header_140AF2DE0
{
    char unk0x00[0x14];
    unsigned int nHead;                            // 0x14
    unsigned int nTail;                            // 0x18
    Node_140AF2DE0 aNodes[1];               // 0x1C
};

struct Map_140AF2DE0
{
    int* pBuckets;                          // 0x00
    MapEntry_140AF2DE0* pEntries;           // 0x08
    int* pNext;                             // 0x10
    char unk0x18[0x08];
    unsigned int nBuckets;                  // 0x20
};

struct Lru_140AF2DE0
{
    char unk0x00[0x28];
    Header_140AF2DE0* pHeader;              // 0x28
    Node_140AF2DE0* pEnd;                   // 0x30
    char unk0x38[0x18];
    Map_140AF2DE0 tMap;                     // 0x50

    void Remove(unsigned int nIndex, bool bExpected);
};

// 0x0000000140AF2DE0
void Lru_140AF2DE0::Remove(unsigned int nIndex, bool bExpected)
{
    Header_140AF2DE0* pList = pHeader;
    Node_140AF2DE0* pStop = pEnd;
    Node_140AF2DE0& tNode = pList->aNodes[nIndex];
    unsigned int nNext = tNode.nNext;
    if (pList->nHead == nIndex)
    {
        pList->nHead = nNext;
        if (nNext != 0xFFFFFFFFu)
            pList->aNodes[nNext].nPrev = 0xFFFFFFFFu;
        else
            pList->nTail = 0xFFFFFFFFu;
    }
    else
    {
        unsigned int nPrev = tNode.nPrev;
        pList->aNodes[nPrev].nNext = nNext;
        if (nNext != 0xFFFFFFFFu)
            pList->aNodes[nNext].nPrev = nPrev;
        else
            pList->nTail = nPrev;
    }

    Node_140AF2DE0* pLast = pStop - 1;
    if (&tNode == pLast)
    {
        --pEnd;
        return;
    }

    int nFound = sub_0000000140AF3110((Table_0000000140AF3110*)&tMap, (const Key_0000000140AF3110*)&pLast->tKey, (tMap.nBuckets - 1) & (unsigned int)pLast->tKey.nId);
    MapEntry_140AF2DE0* pEntry = nFound != -1 ? &tMap.pEntries[(unsigned int)nFound] : nullptr;
    if (bExpected)
    {
        if (!pEntry)
        {
            tNode = Node_140AF2DE0{};
            sub_0000000140B57020("cascLRU", 4, "<>", 0, "Expected `key` inside lru map during removal.");
            return;
        }
    }
    else if (pEntry)
    {
        sub_0000000140B57020("cascLRU", 4, "<>", 0, "Did not expect `key` inside lru map during removal.");
    }

    tNode.tKey = pLast->tKey;
    unsigned int nLastPrev = pLast->nPrev;
    unsigned int nLastNext = pLast->nNext;
    tNode.nNext = nLastNext;
    tNode.nPrev = nLastPrev;
    if (nLastPrev == 0xFFFFFFFFu)
        pList->nHead = nIndex;
    else
        pList->aNodes[nLastPrev].nNext = nIndex;
    if (nLastNext == 0xFFFFFFFFu)
        pList->nTail = nIndex;
    else
        pList->aNodes[nLastNext].nPrev = nIndex;
    if (pEntry)
        pEntry->nValue = nIndex;
    --pEnd;
}
