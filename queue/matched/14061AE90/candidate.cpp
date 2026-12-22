struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Node_14061AE90
{
    Node_14061AE90* pNext;
};

struct Map_14061AE90
{
    unsigned long long nBucketCount;        // 0x00
    Node_14061AE90** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    char unk18[8];

    __forceinline void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                Node_14061AE90* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node_14061AE90* pNext = pNode->pNext;
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};

struct Object_14061AE90
{
    char unk00[0x20];
    Map_14061AE90 aMaps[4];                 // 0x20

    void sub_000000014061AE90();
};

// 0x000000014061AE90
void Object_14061AE90::sub_000000014061AE90()
{
    aMaps[0].Clear();
    aMaps[1].Clear();
    aMaps[2].Clear();
    aMaps[3].Clear();
}
