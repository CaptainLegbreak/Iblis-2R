struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Element_140850430
{
    char a[0x148];
};
void sub_0000000140533370(Element_140850430* pElement);   // 0x0000000140533370
// iblis: differs this vector holds 0x148-byte elements; the element type in the other caller is a guess
struct Vector_140850430
{
    Element_140850430* pBegin;   // 0x00
    Element_140850430* pEnd;   // 0x08
    Element_140850430* pCapacity;   // 0x10
};
inline void DestroyRange_140850430(Element_140850430* pFirst, Element_140850430* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140533370(pFirst);
}
// 0x0000000140850430
void sub_0000000140850430(Vector_140850430* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_140850430(pVector->pBegin, pVector->pEnd);
        Element_140850430* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
