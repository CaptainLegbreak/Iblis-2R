struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_00000001409A2FA0
{
    char aData[0xB0];
};

void sub_0000000140855A40(Object_00000001409A2FA0* pElement);   // 0x0000000140855A40

struct Array_14088AD60
{
    Object_00000001409A2FA0* pData;               // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10  negative: the buffer is not owned
};

// Destroys every element of the array, then frees its buffer when the array owns it.
// 0x000000014088AD60
void sub_000000014088AD60(Array_14088AD60* pArray)
{
    Object_00000001409A2FA0* pEnd = pArray->pData + pArray->nSize;
    for (Object_00000001409A2FA0* pElement = pArray->pData; pElement != pEnd; ++pElement)
    {
        sub_0000000140855A40(pElement);
    }
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = nullptr;
    }
}
