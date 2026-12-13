struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Element_1408C18C0 { char aData[0x250]; };
void sub_00000001408B7390(Element_1408C18C0* pElement);   // 0x00000001408B7390
struct Vector_1408C18C0
{
    Element_1408C18C0* pBegin;   // 0x00
    Element_1408C18C0* pEnd;   // 0x08
    Element_1408C18C0* pCapacity;   // 0x10
};
inline void DestroyRange_1408C18C0(Element_1408C18C0* pFirst, Element_1408C18C0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001408B7390(pFirst);
}
// 0x00000001408C18C0
void sub_00000001408C18C0(Vector_1408C18C0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_1408C18C0(pVector->pBegin, pVector->pEnd);
        Element_1408C18C0* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
