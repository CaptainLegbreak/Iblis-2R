struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1405BB780
{
    char _unk0x00[0x60];
};

struct Vector_1405BB780
{
    Element_1405BB780* pFirst;      // 0x00
    Element_1405BB780* pLast;       // 0x08
    Element_1405BB780* pEnd;        // 0x10
};

// 0x00000001405BB780
void sub_00000001405BB780(Vector_1405BB780* pVector, Element_1405BB780* pData, unsigned long long nCount, unsigned long long nCapacity)
{
    Element_1405BB780* pOld = pVector->pFirst;
    if (pOld)
        sub_00000001406DC3E0()->Free(pOld);
    pVector->pFirst = pData;
    pVector->pLast = pData + nCount;
    pVector->pEnd = pData + nCapacity;
}
