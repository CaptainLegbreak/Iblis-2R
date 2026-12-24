struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Object_14050E800 { 
    ~Object_14050E800();   // 0x000000014050E800
char aData[0x250]; };
struct Vector_14052DBE0
{
    Object_14050E800* pBegin;   // 0x00
    Object_14050E800* pEnd;   // 0x08
    Object_14050E800* pCapacity;   // 0x10
};
inline void DestroyRange_14052DBE0(Object_14050E800* pFirst, Object_14050E800* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Object_14050E800();
}
// 0x000000014052DBE0
void sub_000000014052DBE0(Vector_14052DBE0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14052DBE0(pVector->pBegin, pVector->pEnd);
        Object_14050E800* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
