struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_140C0E4A0 { char aData[0x68]; };

struct Message_140CF5610;
void sub_0000000140CF5610(Message_140CF5610* pMessage);   // 0x0000000140CF5610

struct Array_140C0E4A0
{
    Element_140C0E4A0* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// Destroys every element, then frees the storage when the array owns it.
// 0x0000000140C0E4A0
void sub_0000000140C0E4A0(Array_140C0E4A0* pArray)
{
    Element_140C0E4A0* pEnd = pArray->pData + pArray->nCount;
    for (Element_140C0E4A0* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_0000000140CF5610((Message_140CF5610*)pElement);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
