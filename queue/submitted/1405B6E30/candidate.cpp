struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1405B6E30
{
    char unk0x00[0x50];
    void* pData;                            // 0x50
    long long nSize;                        // 0x58
    long long nCapacity;                    // 0x60  negative: the buffer is not owned
    char unk0x68[0x80 - 0x68];
};

// Frees the owned buffer at 0x50 of every element in [pBegin, pEnd).
// 0x00000001405B6E30
void sub_00000001405B6E30(Element_1405B6E30* pBegin, Element_1405B6E30* pEnd)
{
    for (; pBegin != pEnd; ++pBegin)
    {
        if (pBegin->nCapacity >= 0)
        {
            void* pData = pBegin->pData;
            sub_0000000140BB4BD0()->Free(pData);
            pBegin->pData = nullptr;
        }
    }
}
