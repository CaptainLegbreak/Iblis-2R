struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1408B78D0
{
    char _unk0x00[0xA0];
};

struct Vector_1408B78D0
{
    Element_1408B78D0* pFirst;      // 0x00
    Element_1408B78D0* pLast;       // 0x08
    Element_1408B78D0* pEnd;        // 0x10
};

// 0x00000001408B78D0
void sub_00000001408B78D0(Vector_1408B78D0* pVector, Element_1408B78D0* pData, unsigned long long nCount, unsigned long long nCapacity)
{
    Element_1408B78D0* pOld = pVector->pFirst;
    if (pOld)
        sub_00000001406DC3E0()->Free(pOld);
    pVector->pFirst = pData;
    pVector->pLast = pData + nCount;
    pVector->pEnd = pData + nCapacity;
}
