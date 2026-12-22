// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00;
struct AllocatorVtbl_1413848A0
{
    void* pSlot0;
    void* (*pfnAlloc)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl_1413848A0* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
};
struct Total_1413848A0
{
    unsigned long long nSum;
    int nCount = 0;
};
struct Node_140CA9E50
{
    Node_140CA9E50* pNext;                  // 0x00
    String_140CA9E50 tKey;                  // 0x08
    Total_1413848A0 tValue;                 // 0x30
};
unsigned long long sub_0000000140064860(const char* pData, unsigned long long nSize);   // 0x0000000140064860
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pHash, unsigned long long nBuckets);   // 0x0000000140086D30

struct Map_1413848A0
{
    unsigned long long nBuckets;            // 0x00
    Node_140CA9E50** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    __forceinline Total_1413848A0& operator[](const String_140CA9E50& tKey)
    {
        if (!ppBuckets)
            sub_0000000140086D30((Set_140086D30*)this, nBuckets);
        Node_140CA9E50** ppAll = ppBuckets;
        unsigned long long nHash = sub_0000000140064860(tKey.pData, tKey.nSize);
        unsigned long long nIndex = nHash & (nBuckets - 1);
        Node_140CA9E50** ppBucket = &ppAll[nIndex];
        Node_140CA9E50* pNode = *sub_0000000140069FB0(nIndex, ppBucket, &tKey);
        if (!pNode)
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            auto pfnAlloc = pAllocator->pVtbl->pfnAlloc;
            pNode = (Node_140CA9E50*)pfnAlloc(pAllocator, sizeof(Node_140CA9E50), 0x10);
            pNode->pNext = *ppBucket;
            sub_000000014005CDA0(&pNode->tKey, tKey.pData, tKey.nSize);
            new (&pNode->tValue) Total_1413848A0();
            *ppBucket = pNode;
            ++nSize;
            if ((float)nSize / (float)nBuckets > fMaxLoadFactor)
                sub_0000000140086D30((Set_140086D30*)this, nBuckets * 2);
        }
        return pNode->tValue;
    }
};

struct Stats_1413848A0
{
    char pad0x000[0x398];
    Map_1413848A0 tTotals;                  // 0x398
};
struct Listener_1413848A0
{
    void* p00;
    Stats_1413848A0* pStats;                // 0x08
};

// Adds an amount to the named total and counts it.
// 0x00000001413848A0
void sub_00000001413848A0(Listener_1413848A0* pThis, const String_140CA9E50& tName, const unsigned int& nAmount)
{
    const unsigned int n = nAmount;
    Total_1413848A0& tTotal = pThis->pStats->tTotals[tName];
    tTotal.nSum += n;
    ++tTotal.nCount;
}
