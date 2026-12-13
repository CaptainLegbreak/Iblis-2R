struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140979C10
{
    char unk0x00[0x08];
    void* pData;                            // 0x08
    long long nSize;                        // 0x10
    long long nCapacity;                    // 0x18  negative: the buffer is not owned
};

// Frees the owned buffer at 0x08 of every element in [pBegin, pEnd).
// 0x0000000140979C10
void sub_0000000140979C10(Element_140979C10* pBegin, Element_140979C10* pEnd)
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
