struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Element_140574BC0 { char aData[0xD8]; };
void sub_000000014057CA60(Element_140574BC0* pElement);   // 0x000000014057CA60
struct Vector_14059C430
{
    Element_140574BC0* pBegin;   // 0x00
    Element_140574BC0* pEnd;   // 0x08
    Element_140574BC0* pCapacity;   // 0x10
};
inline void DestroyRange_14059C430(Element_140574BC0* pFirst, Element_140574BC0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_000000014057CA60(pFirst);
}
// 0x000000014059C430
void sub_000000014059C430(Vector_14059C430* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14059C430(pVector->pBegin, pVector->pEnd);
        Element_140574BC0* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
