struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Element_14052B730
{
    char a[0x1A0];
};
void sub_0000000140534320(Element_14052B730* pElement);   // 0x0000000140534320
struct Vector_14054C1E0
{
    Element_14052B730* pBegin;   // 0x00
    Element_14052B730* pEnd;   // 0x08
    Element_14052B730* pCapacity;   // 0x10
};
inline void DestroyRange_14054C1E0(Element_14052B730* pFirst, Element_14052B730* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140534320(pFirst);
}
// 0x000000014054C1E0
void sub_000000014054C1E0(Vector_14054C1E0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14054C1E0(pVector->pBegin, pVector->pEnd);
        Element_14052B730* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
