#include <cstdint>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60


struct String_140C2E2D0
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10

    ~String_140C2E2D0()
    {
        if (nCapacity >= 0)
        {
            const char* pOwned = pData;
            sub_0000000140B3AC60()->Free(const_cast<char*>(pOwned));
        }
    }
};

struct Node_140C2E2D0
{
    char _unk00[0x58];
    int nValue;                 // 0x58
};

uint64_t sub_000000014005F960(const void* key, uint64_t len);   // 0x000000014005F960
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

struct Table_140C2E2D0
{
    char _unk000[0x340];
    unsigned long long nBucketCount;    // 0x348
    Node_140C2E2D0** ppBuckets;         // 0x350
};

// 0x0000000140C2E2D0
int sub_0000000140C2E2D0(Table_140C2E2D0* pThis, String_140C2E2D0 tKey)
{
    int nResult;
    Node_140C2E2D0** ppBuckets = pThis->ppBuckets;
    Node_140C2E2D0* pNode;
    if (ppBuckets)
    {
        unsigned long long nHash = sub_000000014005F960((const void*)tKey.pData, tKey.nSize);
        unsigned long long nIndex = (pThis->nBucketCount - 1) & nHash;
        pNode = *sub_0000000140064A60(nIndex, &ppBuckets[nIndex], &tKey);
    }
    else
        pNode = 0;
    if (pNode)
        nResult = pNode->nValue;
    else
        nResult = 3;
    return nResult;
}
