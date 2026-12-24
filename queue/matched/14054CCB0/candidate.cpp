struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Element_14054CCB0
{
    char _unk0x00[0x60];
};

struct Vector_14054CCB0
{
    Element_14054CCB0* pFirst;      // 0x00
    Element_14054CCB0* pLast;       // 0x08
    Element_14054CCB0* pEnd;        // 0x10
};

// 0x000000014054CCB0
void sub_000000014054CCB0(Vector_14054CCB0* pVector, Element_14054CCB0* pData, unsigned long long nCount, unsigned long long nCapacity)
{
    Element_14054CCB0* pOld = pVector->pFirst;
    if (pOld)
        sub_000000014066C7B0()->Free(pOld);
    pVector->pFirst = pData;
    pVector->pLast = pData + nCount;
    pVector->pEnd = pData + nCapacity;
}
