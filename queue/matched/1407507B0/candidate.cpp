// Deletes each owned object (virtual deleting destructor, slot 2), then frees the array's storage when owned and
// clears the data pointer.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_00000001407507B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void* Delete(unsigned int nFlags);
};

struct Array_00000001407507B0
{
    Object_00000001407507B0** pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// 0x00000001407507B0
void sub_00000001407507B0(Array_00000001407507B0* pArray)
{
    for (Object_00000001407507B0** p = pArray->pData, **pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
    {
        if (*p)
            (*p)->Delete(1);
    }
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
