struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Owned_1400C3D00
{
    virtual ~Owned_1400C3D00();
};

struct Array_1400C3D00
{
    Owned_1400C3D00** pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// Deletes every owned element, then frees the storage when the array owns it.
// 0x00000001400C3D00
void sub_00000001400C3D00(Array_1400C3D00* pArray)
{
    Owned_1400C3D00** pEnd = pArray->pData + pArray->nCount;
    for (Owned_1400C3D00** pElement = pArray->pData; pElement != pEnd; ++pElement)
        delete *pElement;
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
