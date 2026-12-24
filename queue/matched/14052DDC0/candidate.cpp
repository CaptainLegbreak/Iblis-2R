struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Object_1404F2680 { char aData[0xB8]; };
void sub_00000001404F2680(Object_1404F2680* pElement);   // 0x00000001404F2680
struct Vector_14052DDC0
{
    Object_1404F2680* pBegin;   // 0x00
    Object_1404F2680* pEnd;   // 0x08
    Object_1404F2680* pCapacity;   // 0x10
};
inline void DestroyRange_14052DDC0(Object_1404F2680* pFirst, Object_1404F2680* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001404F2680(pFirst);
}
// 0x000000014052DDC0
void sub_000000014052DDC0(Vector_14052DDC0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14052DDC0(pVector->pBegin, pVector->pEnd);
        Object_1404F2680* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
