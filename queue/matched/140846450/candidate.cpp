struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Element_140846450
{
    char _unk0x00[0xA0];
};

struct Vector_140846450
{
    Element_140846450* pFirst;      // 0x00
    Element_140846450* pLast;       // 0x08
    Element_140846450* pEnd;        // 0x10
};

// 0x0000000140846450
void sub_0000000140846450(Vector_140846450* pVector, Element_140846450* pData, unsigned long long nCount, unsigned long long nCapacity)
{
    Element_140846450* pOld = pVector->pFirst;
    if (pOld)
        sub_000000014066C7B0()->Free(pOld);
    pVector->pFirst = pData;
    pVector->pLast = pData + nCount;
    pVector->pEnd = pData + nCapacity;
}
