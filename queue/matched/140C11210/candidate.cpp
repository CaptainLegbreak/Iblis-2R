struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_140C11210 { char _unk0x00[0x88]; };
struct Message_1406A53E0;
void sub_00000001406A53E0(Message_1406A53E0* pMessage);   // 0x00000001406A53E0

struct Array_140C11210
{
    Element_140C11210* pData;                     // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
};

// Destroys every 0x88-byte element in place, then frees the storage when the array owns it.
// 0x0000000140C11210
void sub_0000000140C11210(Array_140C11210* pArray)
{
    Element_140C11210* pElement = pArray->pData;
    Element_140C11210* pEnd = pElement + pArray->nCount;
    for (; pElement != pEnd; ++pElement)
        sub_00000001406A53E0((Message_1406A53E0*)pElement);

    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
