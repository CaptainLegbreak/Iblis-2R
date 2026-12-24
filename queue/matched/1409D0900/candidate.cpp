struct sub_00000001409D0900_Value
{
    void* pValue; void* pUnk08;
};

struct sub_00000001409D0900_Source
{
    void* pUnk00;
    sub_00000001409D0900_Value tValue;          // 0x08
};

struct sub_00000001409D0900_Pool
{
    void* pUnk00;
    sub_00000001409D0900_Value* pSlots;         // 0x08
    void* pUnk10;
    unsigned long long* pOffsets;           // 0x18
};

// 0x00000001409D0900
void sub_00000001409D0900(void* pThis, sub_00000001409D0900_Pool* pPool, unsigned int nIndex, unsigned int nFirst, unsigned int nCount, sub_00000001409D0900_Source** ppSources)
{
    sub_00000001409D0900_Value* pSlot = &pPool->pSlots[static_cast<unsigned int>(pPool->pOffsets[nIndex]) + nFirst];
    for (unsigned int i = 0; i < nCount; ++i)
        pSlot[i].pValue = ppSources[i]->tValue.pValue;
}
