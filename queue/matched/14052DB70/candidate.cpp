struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Owner { char aData[0xD0]; };
void sub_000000014050E490(Owner*self);   // 0x000000014050E490
struct Vector_14052DB70
{
    Owner* pBegin;   // 0x00
    Owner* pEnd;   // 0x08
    Owner* pCapacity;   // 0x10
};
inline void DestroyRange_14052DB70(Owner* pFirst, Owner* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_000000014050E490(pFirst);
}
// 0x000000014052DB70
void sub_000000014052DB70(Vector_14052DB70* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14052DB70(pVector->pBegin, pVector->pEnd);
        Owner* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
