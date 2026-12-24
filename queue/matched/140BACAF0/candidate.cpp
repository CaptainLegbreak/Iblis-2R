struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Owner_C06F40 { char _unk0x00[0xF0]; };
void sub_0000000140B8C400(Owner_C06F40* pElement);   // 0x0000000140B8C400

struct Array_140BACAF0
{
    Owner_C06F40* pData;                     // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
};

// Destroys every 0xF0-byte element in place, then frees the storage when the array owns it.
// 0x0000000140BACAF0
void sub_0000000140BACAF0(Array_140BACAF0* pArray)
{
    Owner_C06F40* pElement = pArray->pData;
    Owner_C06F40* pEnd = pElement + pArray->nCount;
    for (; pElement != pEnd; ++pElement)
        sub_0000000140B8C400(pElement);

    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
