struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Owner_14128D6C0
{
    ~Owner_14128D6C0();   // 0x000000014128D6C0
    char aData[0x68];
};


struct Array_1412FF020
{
    Owner_14128D6C0* pData;               // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10  negative: the buffer is not owned
};

// Destroys every element of the array, then frees its buffer when the array owns it.
// 0x00000001412FF020
void sub_00000001412FF020(Array_1412FF020* pArray)
{
    Owner_14128D6C0* pEnd = pArray->pData + pArray->nSize;
    for (Owner_14128D6C0* pElement = pArray->pData; pElement != pEnd; ++pElement)
    {
        pElement->~Owner_14128D6C0();
    }
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
        pArray->pData = nullptr;
    }
}
