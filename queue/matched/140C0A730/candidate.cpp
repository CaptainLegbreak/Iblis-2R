struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_0000000140C0B150
{
    char pad00[0xE8];
};
void sub_0000000140C0B150(Object_0000000140C0B150* pElement);   // 0x0000000140C0B150

struct Array_140C0A730
{
    Object_0000000140C0B150* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned
};

// 0x0000000140C0A730
void sub_0000000140C0A730(Array_140C0A730* pArray)
{
    Object_0000000140C0B150* pEnd = pArray->pData + pArray->nCount;
    for (Object_0000000140C0B150* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_0000000140C0B150(pElement);
    if (pArray->nCapacity >= 0)
    {
        Object_0000000140C0B150* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = nullptr;
    }
}
