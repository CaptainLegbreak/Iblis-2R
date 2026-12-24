struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_1409E38C0
{
    char unk0x00[0x10];
    void* pData;                            // 0x10
    long long nSize;                        // 0x18
    long long nCapacity;                    // 0x20  negative: the buffer is not owned
};

// Frees the owned buffer at 0x10 of every element in [pBegin, pEnd).
// 0x00000001409E38C0
void sub_00000001409E38C0(Element_1409E38C0* pBegin, Element_1409E38C0* pEnd)
{
    for (; pBegin != pEnd; ++pBegin)
    {
        if (pBegin->nCapacity >= 0)
        {
            void* pData = pBegin->pData;
            sub_0000000140B3AC60()->Free(pData);
            pBegin->pData = nullptr;
        }
    }
}
