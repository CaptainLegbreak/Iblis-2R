// Resets a string-keyed table: empties its four strings and two counters and frees every node (two owned strings
// each) from every bucket, leaving the bucket array in place but empty.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string whose buffer is owned while the capacity is not negative.
struct String_141455520
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    void Clear()
    {
        *pData = 0;
        nSize = 0;
    }
    void Release()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};

struct Node_141455520
{
    Node_141455520* pNext;                  // 0x00
    String_141455520 strKey;                // 0x08
    char pad20[0x10];
    String_141455520 strValue;              // 0x30
};

struct Buckets_141455520
{
    unsigned long long nBuckets;            // 0x00
    Node_141455520** ppBuckets;             // 0x08
    unsigned long long nNodes;              // 0x10
    char pad18[0x08];

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                Node_141455520* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node_141455520* pNext = pNode->pNext;
                    pNode->strValue.Release();
                    pNode->strKey.Release();
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nNodes = 0;
    }
};

struct Table_141455520
{
    String_141455520 strName;               // 0x00
    char pad18[0x10];
    int nCount28;                           // 0x28
    char pad2C[0x04];
    String_141455520 strPath;               // 0x30
    char pad48[0x10];
    Buckets_141455520 tBuckets;             // 0x58
    String_141455520 strExtra;              // 0x78
    char pad90[0x10];
    int nCountA0;                           // 0xA0
    short nFlagsA4;                         // 0xA4
    char padA6[0x02];
    String_141455520 strLast;               // 0xA8
};

// 0x0000000141455520
void sub_0000000141455520(Table_141455520* pThis)
{
    pThis->strName.Clear();
    pThis->nCount28 = 0;
    pThis->strPath.Clear();
    pThis->tBuckets.Clear();
    pThis->strExtra.Clear();
    pThis->nFlagsA4 = 0;
    pThis->strLast.Clear();
    pThis->nCountA0 = 0;
}
