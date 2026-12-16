struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_140111460
{
    void* pData;
    long long nSize;
    long long nCapacity;
    ~Buffer_140111460()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Node_140111460
{
    Node_140111460* pNext;        // 0x00
    Buffer_140111460 tKey;        // 0x08
    char aPad20[0xA0];
    Buffer_140111460 tValue;      // 0xC0
};

struct Map_140111460
{
    unsigned long long nBuckets;      // 0x00
    Node_140111460** ppBuckets;       // 0x08
    void ClearBucket(unsigned long long nBucket)
    {
        Node_140111460* pNode = ppBuckets[nBucket];
        while (pNode)
        {
            Node_140111460* pNext = pNode->pNext;
            pNode->~Node_140111460();
            sub_0000000140BB4BD0()->Free(pNode);
            pNode = pNext;
        }
    }
};

// 0x0000000140111460
void sub_0000000140111460(Map_140111460* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long i = 0; i < pMap->nBuckets; ++i)
        {
            for (Node_140111460* pNode = pMap->ppBuckets[i]; pNode != nullptr; )
            {
                Node_140111460* pNext = pNode->pNext;
                pNode->~Node_140111460();
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140BB4BD0()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
