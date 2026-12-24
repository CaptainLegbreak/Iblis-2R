struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Message_140CF70E0 { char _unk0x00[0xB0]; };
void sub_0000000140CF70E0(Message_140CF70E0* pThis);   // 0x0000000140CF70E0

struct Array_140C0AEF0
{
    Message_140CF70E0* pData;                     // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
};

// Destroys every 0xB0-byte element in place, then frees the storage when the array owns it.
// 0x0000000140C0AEF0
void sub_0000000140C0AEF0(Array_140C0AEF0* pArray)
{
    Message_140CF70E0* pElement = pArray->pData;
    Message_140CF70E0* pEnd = pElement + pArray->nCount;
    for (; pElement != pEnd; ++pElement)
        sub_0000000140CF70E0(pElement);

    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
