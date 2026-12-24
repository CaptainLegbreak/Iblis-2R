// iblis: std:c++17
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

struct Node_1404A9D50
{
    Node_1404A9D50* pNext;                      // 0x00
};
struct Iterator_1404A9D50
{
    Node_1404A9D50* pNode;                      // 0x00
    Node_1404A9D50** ppBucket;                  // 0x08
    Node_1404A9D50** ppEnd;                     // 0x10
};
struct Map_1404A9D50
{
    unsigned long long nBuckets;                // 0x00
    Node_1404A9D50** ppBuckets;                 // 0x08
    unsigned long long nCount;                  // 0x10

    Iterator_1404A9D50 Erase(Iterator_1404A9D50 tWhere);   // 0x00000001404A9D50

    Iterator_1404A9D50 Find(unsigned int nKey) { if (!ppBuckets) { Iterator_1404A9D50 t; t.pNode=nullptr; t.ppBucket=ppBuckets + nBuckets; t.ppEnd=ppBuckets + nBuckets; return t; } Node_1404A9D50** ppBucket = &ppBuckets[nKey & (nBuckets - 1)]; Node_1404A9D50** ppLink = ppBucket; Node_1404A9D50* pNode = *ppLink; while (pNode) { if (nKey == ((const unsigned int*)pNode)[2]) break; ppLink = &pNode->pNext; pNode = *ppLink; } pNode = *ppLink; if (!pNode) { Iterator_1404A9D50 t; t.pNode=nullptr; t.ppBucket=ppBuckets + nBuckets; if ((int)(long long)(nBuckets)) { _ReadWriteBarrier(); } t.ppEnd=ppBuckets + nBuckets; return t; } Iterator_1404A9D50 t; t.pNode=pNode; t.ppBucket=ppBucket; t.ppEnd=ppBuckets + nBuckets; return t; }
};

struct Node_14074C090;
void sub_00000001405DF810(Node_14074C090** ppHead, Node_14074C090* pNode);   // 0x00000001405DF810
struct HashTable_14074B6C0;
int sub_000000014074B6C0(HashTable_14074B6C0* pTable, const unsigned int* pKey);   // 0x000000014074B6C0

struct Entry_14074B4D0 : Node_1404A9D50
{
    unsigned int nKey;                          // 0x08
    Node_14074C090* pListed;                    // 0x10
};

struct Guard_14074B4D0
{
    CRITICAL_SECTION* p;
    Guard_14074B4D0(CRITICAL_SECTION* q) : p(q) { EnterCriticalSection(p); }
    ~Guard_14074B4D0() { LeaveCriticalSection(p); }
};

struct Order_14074B4D0
{
    CRITICAL_SECTION tLock;                     // 0x00
    char aUnknown28[0x38 - 0x28];
    Map_1404A9D50 tMap;                         // 0x38
    char aUnknown50[0x58 - 0x50];
    Node_14074C090* pListHead;                  // 0x58
    void Remove(unsigned int nKey)
    {
        Guard_14074B4D0 tGuard(&tLock);
        Iterator_1404A9D50 tFound = tMap.Find(nKey);
        if (tFound.pNode)
        {
            sub_00000001405DF810(&pListHead, ((Entry_14074B4D0*)tFound.pNode)->pListed);
            tMap.Erase(tFound);
        }
    }
};

struct Values_14074B4D0
{
    CRITICAL_SECTION tLock;                     // 0x00
    char aTable[0x20];                          // 0x28
};

struct Cache_14074B4D0
{
    Values_14074B4D0 tValues;                   // 0x00
    Order_14074B4D0 tOrder;                     // 0x48
};

// Drops the entry for *pKey: from the order list and its map under one lock, from the values under the other.
// 0x000000014074B4D0
void sub_000000014074B4D0(Cache_14074B4D0* pCache, const unsigned int* pKey)
{
    pCache->tOrder.Remove(*pKey);
    {
        Guard_14074B4D0 tGuard(&pCache->tValues.tLock);
        sub_000000014074B6C0((HashTable_14074B6C0*)pCache->tValues.aTable, pKey);
    }
}
