struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Element_14059A060
{
    char a[0x1A0];
};
void sub_00000001405A2C50(Element_14059A060* pElement);   // 0x00000001405A2C50
struct Vector_1405BACB0
{
    Element_14059A060* pBegin;   // 0x00
    Element_14059A060* pEnd;   // 0x08
    Element_14059A060* pCapacity;   // 0x10
};
inline void DestroyRange_1405BACB0(Element_14059A060* pFirst, Element_14059A060* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001405A2C50(pFirst);
}
// 0x00000001405BACB0
void sub_00000001405BACB0(Vector_1405BACB0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_1405BACB0(pVector->pBegin, pVector->pEnd);
        Element_14059A060* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
