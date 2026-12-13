struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_140087250
{
    void* pData;
    long long nSize;
    long long nCapacity;   // negative: the buffer is not owned
};

struct Element_140087250
{
    void* pUnk00;
    Array_140087250 tArray;                 // 0x08
    char unk0x20[0x40 - 0x20];
};

// Frees the owned buffer of every element in [pBegin, pEnd).
// 0x0000000140087250
void sub_0000000140087250(Element_140087250* pBegin, Element_140087250* pEnd)
{
    for (; pBegin != pEnd; ++pBegin)
    {
        if (pBegin->tArray.nCapacity >= 0)
        {
            void* pData = pBegin->tArray.pData;
            sub_0000000140BB4BD0()->Free(pData);
            pBegin->tArray.pData = nullptr;
        }
    }
}
