struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Element_140538710 { char aData[0xC8]; };
void sub_0000000140539A60(Element_140538710* pElement);   // 0x0000000140539A60
struct Vector_14053D740
{
    Element_140538710* pBegin;   // 0x00
    Element_140538710* pEnd;   // 0x08
    Element_140538710* pCapacity;   // 0x10
};
inline void DestroyRange_14053D740(Element_140538710* pFirst, Element_140538710* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140539A60(pFirst);
}
// 0x000000014053D740
void sub_000000014053D740(Vector_14053D740* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14053D740(pVector->pBegin, pVector->pEnd);
        Element_140538710* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
