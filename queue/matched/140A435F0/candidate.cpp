struct sub_0000000140A435F0_Value
{
    void* pValue; void* pUnk08;
};

struct sub_0000000140A435F0_Source
{
    void* pUnk00;
    sub_0000000140A435F0_Value tValue;          // 0x08
};

struct sub_0000000140A435F0_Pool
{
    void* pUnk00;
    sub_0000000140A435F0_Value* pSlots;         // 0x08
    void* pUnk10;
    unsigned long long* pOffsets;           // 0x18
};

// 0x0000000140A435F0
void sub_0000000140A435F0(void* pThis, sub_0000000140A435F0_Pool* pPool, unsigned int nIndex, unsigned int nFirst, unsigned int nCount, sub_0000000140A435F0_Source** ppSources)
{
    sub_0000000140A435F0_Value* pSlot = &pPool->pSlots[static_cast<unsigned int>(pPool->pOffsets[nIndex]) + nFirst];
    for (unsigned int i = 0; i < nCount; ++i)
        pSlot[i].pValue = ppSources[i]->tValue.pValue;
}
