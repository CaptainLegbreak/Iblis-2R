struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Element_1408C1850 { char aData[0x2D0]; };
void sub_00000001408B7170(Element_1408C1850* pElement);   // 0x00000001408B7170
struct Vector_1408C1850
{
    Element_1408C1850* pBegin;   // 0x00
    Element_1408C1850* pEnd;   // 0x08
    Element_1408C1850* pCapacity;   // 0x10
};
inline void DestroyRange_1408C1850(Element_1408C1850* pFirst, Element_1408C1850* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001408B7170(pFirst);
}
// 0x00000001408C1850
void sub_00000001408C1850(Vector_1408C1850* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_1408C1850(pVector->pBegin, pVector->pEnd);
        Element_1408C1850* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
