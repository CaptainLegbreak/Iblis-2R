struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140A565B0
{
    char unk0x00[0x10];
    void* pData;                            // 0x10
    long long nSize;                        // 0x18
    long long nCapacity;                    // 0x20  negative: the buffer is not owned
};

// Frees the owned buffer at 0x10 of every element in [pBegin, pEnd).
// 0x0000000140A565B0
void sub_0000000140A565B0(Element_140A565B0* pBegin, Element_140A565B0* pEnd)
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
