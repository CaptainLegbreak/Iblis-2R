struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct sub_00000001405753E0_Element { char aData[0x250]; };
void sub_000000014057D210(sub_00000001405753E0_Element* pElement);   // 0x000000014057D210
struct Vector_14059C510
{
    sub_00000001405753E0_Element* pBegin;   // 0x00
    sub_00000001405753E0_Element* pEnd;   // 0x08
    sub_00000001405753E0_Element* pCapacity;   // 0x10
};
inline void DestroyRange_14059C510(sub_00000001405753E0_Element* pFirst, sub_00000001405753E0_Element* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_000000014057D210(pFirst);
}
// 0x000000014059C510
void sub_000000014059C510(Vector_14059C510* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14059C510(pVector->pBegin, pVector->pEnd);
        sub_00000001405753E0_Element* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
