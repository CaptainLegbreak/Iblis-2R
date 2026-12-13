struct IAllocator_1405B7240
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Element_1405B7240
{
    void* pData;
    long long nSize;
    long long nCapacity;   // negative: the buffer is not owned
    char pad_18[0x98 - 0x18];
};

// Frees the owned buffer of every element in [pBegin, pEnd).
// 0x00000001405B7240
void sub_00000001405B7240(Element_1405B7240* pBegin, Element_1405B7240* pEnd)
{
    for (; pBegin != pEnd; ++pBegin)
    {
        if (pBegin->nCapacity >= 0)
        {
            if (pBegin->pData)
                reinterpret_cast<IAllocator_1405B7240*>(&g_0000000141D0CEA0)->Free(pBegin->pData);
            pBegin->pData = nullptr;
        }
    }
}
