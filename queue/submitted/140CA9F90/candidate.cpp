struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Element_140CA9F90
{
    virtual ~Element_140CA9F90();
};
typedef Element_140CA9F90* ElementPtr_140CA9F90;

struct Array_140CA9F90
{
    ElementPtr_140CA9F90* pData;                    // 0x00
    unsigned long long nCount;     // 0x08
    long long nCapacity;           // 0x10, negative: storage not owned
};

// Releases an array of owned polymorphic pointers: deletes each object, then frees the storage when the array
// owns it.
// 0x0000000140CA9F90
void sub_0000000140CA9F90(Array_140CA9F90* pArray)
{
    for (ElementPtr_140CA9F90* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
        delete *p;
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
