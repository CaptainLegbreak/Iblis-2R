struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140597360
{
    void* pData;            // 0x00
    unsigned long long nCount;
    long long nCapacity;    // 0x10, negative: storage not owned
    char _unk0x18[0x10];
};

inline void ReleaseBuffer_140597360(Element_140597360& element)
{
    if (element.nCapacity >= 0)
    {
        void* pMemory = element.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        element.pData = nullptr;
    }
}

// Destroys a range of elements.
// 0x0000000140597360
void sub_0000000140597360(Element_140597360* pFirst, Element_140597360* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        ReleaseBuffer_140597360(*pFirst);
}
