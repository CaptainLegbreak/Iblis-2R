struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Element_1408C1930
{
    char a[0x148];
};
void sub_00000001405A1CA0(Element_1408C1930* pElement);   // 0x00000001405A1CA0
// iblis: differs this vector holds 0x148-byte elements; the element type in the other caller is a guess
struct Vector_1408C1930
{
    Element_1408C1930* pBegin;   // 0x00
    Element_1408C1930* pEnd;   // 0x08
    Element_1408C1930* pCapacity;   // 0x10
};
inline void DestroyRange_1408C1930(Element_1408C1930* pFirst, Element_1408C1930* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001405A1CA0(pFirst);
}
// 0x00000001408C1930
void sub_00000001408C1930(Vector_1408C1930* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_1408C1930(pVector->pBegin, pVector->pEnd);
        Element_1408C1930* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
