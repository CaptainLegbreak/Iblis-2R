struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct sub_0000000140575110_Element { char aData[0xD0]; };
void sub_000000014057CEA0(sub_0000000140575110_Element* pElement);   // 0x000000014057CEA0
struct Vector_14059C4A0
{
    sub_0000000140575110_Element* pBegin;   // 0x00
    sub_0000000140575110_Element* pEnd;   // 0x08
    sub_0000000140575110_Element* pCapacity;   // 0x10
};
inline void DestroyRange_14059C4A0(sub_0000000140575110_Element* pFirst, sub_0000000140575110_Element* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_000000014057CEA0(pFirst);
}
// 0x000000014059C4A0
void sub_000000014059C4A0(Vector_14059C4A0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14059C4A0(pVector->pBegin, pVector->pEnd);
        sub_0000000140575110_Element* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
