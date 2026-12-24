struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Object_14050EB30 { 
    ~Object_14050EB30();   // 0x000000014050EB30
char aData[0x88]; };
struct Vector_14052DF20
{
    Object_14050EB30* pBegin;   // 0x00
    Object_14050EB30* pEnd;   // 0x08
    Object_14050EB30* pCapacity;   // 0x10
};
inline void DestroyRange_14052DF20(Object_14050EB30* pFirst, Object_14050EB30* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Object_14050EB30();
}
// 0x000000014052DF20
void sub_000000014052DF20(Vector_14052DF20* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14052DF20(pVector->pBegin, pVector->pEnd);
        Object_14050EB30* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
