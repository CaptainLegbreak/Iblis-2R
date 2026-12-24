struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_1401385A0
{
    virtual ~Object_1401385A0();
};

struct Node_1401385A0
{
    Node_1401385A0* pNext;          // 0x00
    unsigned long long nKey;        // 0x08
    Object_1401385A0* pObject;      // 0x10
};

struct Table_1401385A0
{
    void* p00;                      // 0x00
    unsigned long long nBuckets;    // 0x08
    Node_1401385A0** ppBuckets;     // 0x10
    unsigned long long nCount;      // 0x18
};

// Empties the table: deletes each node's owned object, frees the nodes and clears the buckets (the array stays).
// 0x00000001401385A0
void sub_00000001401385A0(Table_1401385A0* pThis)
{
    if (pThis->ppBuckets)
    {
        for (unsigned long long i = 0; i < pThis->nBuckets; ++i)
        {
            Node_1401385A0* pNode = pThis->ppBuckets[i];
            while (pNode)
            {
                Object_1401385A0* pObject = pNode->pObject;
                Node_1401385A0* pNext = pNode->pNext;
                if (pObject)
                    delete pObject;
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
            pThis->ppBuckets[i] = nullptr;
        }
    }
    pThis->nCount = 0;
}
