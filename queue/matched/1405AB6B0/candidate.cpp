struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Node_1405AB6B0
{
    Node_1405AB6B0* pNext;
};

struct Map_1405AB6B0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1405AB6B0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    char unk18[8];

    __forceinline void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                Node_1405AB6B0* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node_1405AB6B0* pNext = pNode->pNext;
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};

struct Object_1405AB6B0
{
    char unk00[0x20];
    Map_1405AB6B0 aMaps[4];                 // 0x20

    void sub_00000001405AB6B0();
};

// 0x00000001405AB6B0
void Object_1405AB6B0::sub_00000001405AB6B0()
{
    aMaps[0].Clear();
    aMaps[1].Clear();
    aMaps[2].Clear();
    aMaps[3].Clear();
}
