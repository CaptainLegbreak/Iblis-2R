struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Object_14057D540 { 
    ~Object_14057D540();   // 0x000000014057D540
char aData[0x88]; };
struct Vector_14059C850
{
    Object_14057D540* pBegin;   // 0x00
    Object_14057D540* pEnd;   // 0x08
    Object_14057D540* pCapacity;   // 0x10
};
inline void DestroyRange_14059C850(Object_14057D540* pFirst, Object_14057D540* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Object_14057D540();
}
// 0x000000014059C850
void sub_000000014059C850(Vector_14059C850* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14059C850(pVector->pBegin, pVector->pEnd);
        Object_14057D540* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
