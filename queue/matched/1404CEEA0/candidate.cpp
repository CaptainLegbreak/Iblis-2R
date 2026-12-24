struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Element_1404C9E70 { char aData[0xC8]; };
void sub_00000001404CB1C0(Element_1404C9E70* pElement);   // 0x00000001404CB1C0
struct Vector_1404CEEA0
{
    Element_1404C9E70* pBegin;   // 0x00
    Element_1404C9E70* pEnd;   // 0x08
    Element_1404C9E70* pCapacity;   // 0x10
};
inline void DestroyRange_1404CEEA0(Element_1404C9E70* pFirst, Element_1404C9E70* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001404CB1C0(pFirst);
}
// 0x00000001404CEEA0
void sub_00000001404CEEA0(Vector_1404CEEA0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_1404CEEA0(pVector->pBegin, pVector->pEnd);
        Element_1404C9E70* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
