struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Object_140845F10 { char aData[0x250]; };
void sub_0000000140845F10(Object_140845F10* pObject);   // 0x0000000140845F10
struct Vector_1408503C0
{
    Object_140845F10* pBegin;   // 0x00
    Object_140845F10* pEnd;   // 0x08
    Object_140845F10* pCapacity;   // 0x10
};
inline void DestroyRange_1408503C0(Object_140845F10* pFirst, Object_140845F10* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140845F10(pFirst);
}
// 0x00000001408503C0
void sub_00000001408503C0(Vector_1408503C0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_1408503C0(pVector->pBegin, pVector->pEnd);
        Object_140845F10* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
