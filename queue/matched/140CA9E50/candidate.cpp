#include <cstdint>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0


struct String_140CA9E50
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10

    ~String_140CA9E50()
    {
        if (nCapacity >= 0)
        {
            const char* pOwned = pData;
            sub_0000000140BB4BD0()->Free(const_cast<char*>(pOwned));
        }
    }
};

struct Node_140CA9E50
{
    char _unk00[0x58];
    int nValue;                 // 0x58
};

uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

struct Table_140CA9E50
{
    char _unk000[0x348];
    unsigned long long nBucketCount;    // 0x348
    Node_140CA9E50** ppBuckets;         // 0x350
};

// 0x0000000140CA9E50
int sub_0000000140CA9E50(Table_140CA9E50* pThis, String_140CA9E50 tKey)
{
    int nResult;
    Node_140CA9E50** ppBuckets = pThis->ppBuckets;
    Node_140CA9E50* pNode;
    if (ppBuckets)
    {
        unsigned long long nHash = sub_0000000140064860((const void*)tKey.pData, tKey.nSize);
        unsigned long long nIndex = (pThis->nBucketCount - 1) & nHash;
        pNode = *sub_0000000140069FB0(nIndex, &ppBuckets[nIndex], &tKey);
    }
    else
        pNode = 0;
    if (pNode)
        nResult = pNode->nValue;
    else
        nResult = 3;
    return nResult;
}
