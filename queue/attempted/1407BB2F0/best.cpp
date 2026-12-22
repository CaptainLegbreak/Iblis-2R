struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

struct Node_140518110
{
    Node_140518110* pNext;                      // 0x00
};
struct Iterator_140518110
{
    Node_140518110* pNode;                      // 0x00
    Node_140518110** ppBucket;                  // 0x08
    Node_140518110** ppEnd;                     // 0x10
};
struct Map_140518110
{
    unsigned long long nBuckets;                // 0x00
    Node_140518110** ppBuckets;                 // 0x08
    unsigned long long nCount;                  // 0x10

    Iterator_140518110 Erase(Iterator_140518110 tWhere);   // 0x0000000140518110
};

struct Node_1407BBEB0;
void sub_000000014064F130(Node_1407BBEB0** ppHead, Node_1407BBEB0* pNode);   // 0x000000014064F130
struct HashTable_1407BB4E0;
int sub_00000001407BB4E0(HashTable_1407BB4E0* pTable, const unsigned int* pKey);   // 0x00000001407BB4E0

struct Entry_1407BB2F0 : Node_140518110
{
    unsigned int nKey;                          // 0x08
    Node_1407BBEB0* pListed;                    // 0x10
};

struct Cache_1407BB2F0
{
    CRITICAL_SECTION tValueLock;                // 0x00
    char aValues[0x20];                         // 0x28
    CRITICAL_SECTION tOrderLock;                // 0x48
    char aUnknown70[0x80 - 0x70];
    Map_140518110 tOrder;                       // 0x80
    char aUnknown98[0xA0 - 0x98];
    Node_1407BBEB0* pListHead;                  // 0xA0

    bool Find(unsigned int nKey, Iterator_140518110& tFound)
    {
        Node_140518110** const ppBuckets = tOrder.ppBuckets;
        unsigned long long o_nBuckets = tOrder.nBuckets;
        unsigned long long& nBuckets = o_nBuckets;
        if (!ppBuckets)
            return false;
        Node_140518110** ppBucket = &ppBuckets[(nBuckets - 1) & nKey];
        Node_140518110** ppLink = ppBucket;
        for (Node_140518110* pNode = *ppBucket; pNode; pNode = pNode->pNext)
        {
            if (nKey == ((Entry_1407BB2F0*)pNode)->nKey)
                break;
            ppLink = &pNode->pNext;
        }
        Node_140518110* pNode = *ppLink;
        if (!pNode)
            return false;
        tFound.pNode = pNode;
        tFound.ppBucket = ppBucket;
        tFound.ppEnd = ppBuckets + nBuckets;
        return true;
    }
};

// Drops the entry for *pKey: from the order list and its map under one lock, from the values under the other.
// 0x00000001407BB2F0
void sub_00000001407BB2F0(Cache_1407BB2F0* pCache, const unsigned int* pKey)
{
    const unsigned int nKey = *pKey;
    EnterCriticalSection(&pCache->tOrderLock);
    Iterator_140518110 tFound;
    if (pCache->Find(nKey, tFound))
    {
        sub_000000014064F130(&pCache->pListHead, ((Entry_1407BB2F0*)tFound.pNode)->pListed);
        pCache->tOrder.Erase(tFound);
    }
    LeaveCriticalSection(&pCache->tOrderLock);
    EnterCriticalSection(&pCache->tValueLock);
    sub_00000001407BB4E0((HashTable_1407BB4E0*)pCache->aValues, pKey);
    LeaveCriticalSection(&pCache->tValueLock);
}
