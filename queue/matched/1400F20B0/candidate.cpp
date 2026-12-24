struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_1400F20B0
{
    void* pData;
    long long nSize;
    long long nCapacity;
    ~Buffer_1400F20B0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Node_1400F20B0
{
    Node_1400F20B0* pNext;        // 0x00
    Buffer_1400F20B0 tKey;        // 0x08
    char aPad20[0xA0];
    Buffer_1400F20B0 tValue;      // 0xC0
};

struct Map_1400F20B0
{
    unsigned long long nBuckets;      // 0x00
    Node_1400F20B0** ppBuckets;       // 0x08
    void ClearBucket(unsigned long long nBucket)
    {
        Node_1400F20B0* pNode = ppBuckets[nBucket];
        while (pNode)
        {
            Node_1400F20B0* pNext = pNode->pNext;
            pNode->~Node_1400F20B0();
            sub_0000000140B3AC60()->Free(pNode);
            pNode = pNext;
        }
    }
};

// 0x00000001400F20B0
void sub_00000001400F20B0(Map_1400F20B0* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long i = 0; i < pMap->nBuckets; ++i)
        {
            for (Node_1400F20B0* pNode = pMap->ppBuckets[i]; pNode != nullptr; )
            {
                Node_1400F20B0* pNext = pNode->pNext;
                pNode->~Node_1400F20B0();
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140B3AC60()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
