struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_0000000140930360
{
    char aData[0xB0];
};

void sub_00000001407E4890(Object_0000000140930360* pElement);   // 0x00000001407E4890

struct Array_140819960
{
    Object_0000000140930360* pData;               // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10  negative: the buffer is not owned
};

// Destroys every element of the array, then frees its buffer when the array owns it.
// 0x0000000140819960
void sub_0000000140819960(Array_140819960* pArray)
{
    Object_0000000140930360* pEnd = pArray->pData + pArray->nSize;
    for (Object_0000000140930360* pElement = pArray->pData; pElement != pEnd; ++pElement)
    {
        sub_00000001407E4890(pElement);
    }
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
        pArray->pData = nullptr;
    }
}
