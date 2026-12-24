struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Element_14058E540
{
    char _unk0x00[0x30];
};

struct Vector_14058E540
{
    Element_14058E540* pFirst;      // 0x00
    Element_14058E540* pLast;       // 0x08
    Element_14058E540* pEnd;        // 0x10
};

// 0x000000014058E540
void sub_000000014058E540(Vector_14058E540* pVector, Element_14058E540* pData, unsigned long long nCount, unsigned long long nCapacity)
{
    Element_14058E540* pOld = pVector->pFirst;
    if (pOld)
        sub_000000014066C7B0()->Free(pOld);
    pVector->pFirst = pData;
    pVector->pLast = pData + nCount;
    pVector->pEnd = pData + nCapacity;
}
