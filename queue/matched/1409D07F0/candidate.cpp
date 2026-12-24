struct sub_00000001409D07F0_Value
{
    void* aValues[2];
};

struct sub_00000001409D07F0_Source
{
    void* pUnk00;
    sub_00000001409D07F0_Value tValue;          // 0x08
};

struct sub_00000001409D07F0_Pool
{
    void* pUnk00;
    sub_00000001409D07F0_Value* pSlots;         // 0x08
    void* pUnk10;
    unsigned long long* pOffsets;           // 0x18
};

// 0x00000001409D07F0
void sub_00000001409D07F0(void* pThis, sub_00000001409D07F0_Pool* pPool, unsigned int nIndex, unsigned int nFirst, unsigned int nCount, sub_00000001409D07F0_Source** ppSources)
{
    sub_00000001409D07F0_Value* pSlot = &pPool->pSlots[static_cast<unsigned int>(pPool->pOffsets[nIndex]) + nFirst];
    for (unsigned int i = 0; i < nCount; ++i)
        pSlot[i] = ppSources[i]->tValue;
}
