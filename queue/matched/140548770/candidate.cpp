struct IAllocator_140548770
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Element_140548770
{
    void* pData;
    long long nSize;
    long long nCapacity;   // negative: the buffer is not owned
    char pad_18[0x98 - 0x18];
};

// Frees the owned buffer of every element in [pBegin, pEnd).
// 0x0000000140548770
void sub_0000000140548770(Element_140548770* pBegin, Element_140548770* pEnd)
{
    for (; pBegin != pEnd; ++pBegin)
    {
        if (pBegin->nCapacity >= 0)
        {
            if (pBegin->pData)
                reinterpret_cast<IAllocator_140548770*>(&g_0000000141C1DCD0)->Free(pBegin->pData);
            pBegin->pData = nullptr;
        }
    }
}
