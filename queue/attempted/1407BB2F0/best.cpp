// iblis: std:c++17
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

    Iterator_140518110 Find(unsigned int nKey)
    {
        unsigned long long nHeld = nBuckets;
        unsigned long long& nB = nHeld;
        Node_140518110** ppB = ppBuckets;
        Iterator_140518110 tFound;
        if (ppB)
        {
            Node_140518110** ppBucket = &ppB[(nB - 1) & nKey];
            Node_140518110** ppLink = ppBucket;
            for (Node_140518110* p = *ppBucket; p; p = p->pNext)
            {
                if (nKey == ((const unsigned int*)p)[2])
                    break;
                ppLink = &p->pNext;
            }
            if (Node_140518110* pNode = *ppLink)
            {
                tFound.pNode = pNode;
                tFound.ppBucket = ppBucket;
                tFound.ppEnd = ppB + nB;
                return tFound;
            }
        }
        tFound.pNode = nullptr;
        tFound.ppBucket = ppB + nB;
        tFound.ppEnd = ppB + nB;
        return tFound;
    }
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

struct Guard_1407BB2F0
{
    CRITICAL_SECTION* p;
    Guard_1407BB2F0(CRITICAL_SECTION* q) : p(q) { EnterCriticalSection(p); }
    ~Guard_1407BB2F0() { LeaveCriticalSection(p); }
};

struct Order_1407BB2F0
{
    CRITICAL_SECTION tLock;                     // 0x00
    char aUnknown28[0x38 - 0x28];
    Map_140518110 tMap;                         // 0x38
    char aUnknown50[0x58 - 0x50];
    Node_1407BBEB0* pListHead;                  // 0x58
    void Remove(unsigned int nKey)
    {
        Guard_1407BB2F0 tGuard(&tLock);
        Iterator_140518110 tFound = tMap.Find(nKey);
        if (tFound.pNode)
        {
            sub_000000014064F130(&pListHead, ((Entry_1407BB2F0*)tFound.pNode)->pListed);
            tMap.Erase(tFound);
        }
    }
};

struct Values_1407BB2F0
{
    CRITICAL_SECTION tLock;                     // 0x00
    char aTable[0x20];                          // 0x28
};

struct Cache_1407BB2F0
{
    Values_1407BB2F0 tValues;                   // 0x00
    Order_1407BB2F0 tOrder;                     // 0x48
};

// Drops the entry for *pKey: from the order list and its map under one lock, from the values under the other.
// 0x00000001407BB2F0
void sub_00000001407BB2F0(Cache_1407BB2F0* pCache, const unsigned int* pKey)
{
    pCache->tOrder.Remove(*pKey);
    {
        Guard_1407BB2F0 tGuard(&pCache->tValues.tLock);
        sub_00000001407BB4E0((HashTable_1407BB4E0*)pCache->tValues.aTable, pKey);
    }
}
