struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Element_1405061B0 { char aData[0xD8]; };
void sub_000000014050E050(Element_1405061B0* pElement);   // 0x000000014050E050
struct Vector_14052DB00
{
    Element_1405061B0* pBegin;   // 0x00
    Element_1405061B0* pEnd;   // 0x08
    Element_1405061B0* pCapacity;   // 0x10
};
inline void DestroyRange_14052DB00(Element_1405061B0* pFirst, Element_1405061B0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_000000014050E050(pFirst);
}
// 0x000000014052DB00
void sub_000000014052DB00(Vector_14052DB00* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14052DB00(pVector->pBegin, pVector->pEnd);
        Element_1405061B0* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
