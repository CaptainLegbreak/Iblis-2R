struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Object_140845CF0 { char aData[0x2D0]; };
void sub_0000000140845CF0(Object_140845CF0* pThis);   // 0x0000000140845CF0
struct Vector_140850350
{
    Object_140845CF0* pBegin;   // 0x00
    Object_140845CF0* pEnd;   // 0x08
    Object_140845CF0* pCapacity;   // 0x10
};
inline void DestroyRange_140850350(Object_140845CF0* pFirst, Object_140845CF0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140845CF0(pFirst);
}
// 0x0000000140850350
void sub_0000000140850350(Vector_140850350* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_140850350(pVector->pBegin, pVector->pEnd);
        Object_140845CF0* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
