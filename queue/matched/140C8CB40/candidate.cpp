struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140C8CB40 { char _unk0x00[0x88]; };
struct Message_1407150E0;
void sub_00000001407150E0(Message_1407150E0* pMessage);   // 0x00000001407150E0

struct Array_140C8CB40
{
    Element_140C8CB40* pData;                     // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
};

// Destroys every 0x88-byte element in place, then frees the storage when the array owns it.
// 0x0000000140C8CB40
void sub_0000000140C8CB40(Array_140C8CB40* pArray)
{
    Element_140C8CB40* pElement = pArray->pData;
    Element_140C8CB40* pEnd = pElement + pArray->nCount;
    for (; pElement != pEnd; ++pElement)
        sub_00000001407150E0((Message_1407150E0*)pElement);

    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
