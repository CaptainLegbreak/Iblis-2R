struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_1405288B0
{
    void* pData;            // 0x00
    unsigned long long nCount;
    long long nCapacity;    // 0x10, negative: storage not owned
    char _unk0x18[0x58];
};

inline void ReleaseBuffer_1405288B0(Element_1405288B0& element)
{
    if (element.nCapacity >= 0)
    {
        void* pMemory = element.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        element.pData = nullptr;
    }
}

// Destroys a range of elements.
// 0x00000001405288B0
void sub_00000001405288B0(Element_1405288B0* pFirst, Element_1405288B0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        ReleaseBuffer_1405288B0(*pFirst);
}
