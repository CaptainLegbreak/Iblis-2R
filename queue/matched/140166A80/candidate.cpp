struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_140166A80
{
    virtual ~Object_140166A80();
};

struct Node_140166A80
{
    Node_140166A80* pNext;          // 0x00
    unsigned long long nKey;        // 0x08
    Object_140166A80* pObject;      // 0x10
};

struct Table_140166A80
{
    void* p00;                      // 0x00
    unsigned long long nBuckets;    // 0x08
    Node_140166A80** ppBuckets;     // 0x10
    unsigned long long nCount;      // 0x18
};

// Empties the table: deletes each node's owned object, frees the nodes and clears the buckets (the array stays).
// 0x0000000140166A80
void sub_0000000140166A80(Table_140166A80* pThis)
{
    if (pThis->ppBuckets)
    {
        for (unsigned long long i = 0; i < pThis->nBuckets; ++i)
        {
            Node_140166A80* pNode = pThis->ppBuckets[i];
            while (pNode)
            {
                Object_140166A80* pObject = pNode->pObject;
                Node_140166A80* pNext = pNode->pNext;
                if (pObject)
                    delete pObject;
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
            pThis->ppBuckets[i] = nullptr;
        }
    }
    pThis->nCount = 0;
}
