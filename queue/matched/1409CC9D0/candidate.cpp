struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_1409CCB20;
struct Deleter_1409CCB20
{
    void operator()(Object_1409CCB20* pObject) const;   // 0x00000001409CCB20
};

struct PointerArray_1409CC9D0
{
    Object_1409CCB20** pData;              // 0x00
    unsigned long long nCount;     // 0x08
    long long nCapacity;           // 0x10, negative: storage not owned
};

// Releases an array of owned pointers: destroys each live item, then frees the storage when the array owns it.
// 0x00000001409CC9D0
void sub_00000001409CC9D0(PointerArray_1409CC9D0* pArray)
{
    for (Object_1409CCB20** p = pArray->pData, **pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
    {
        if (*p)
            Deleter_1409CCB20()(*p);
    }
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
