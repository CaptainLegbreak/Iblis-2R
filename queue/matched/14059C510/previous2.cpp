struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Object_14057D210 { 
    ~Object_14057D210();   // 0x000000014057D210
char aData[0x250]; };
struct Vector_14059C510
{
    Object_14057D210* pBegin;   // 0x00
    Object_14057D210* pEnd;   // 0x08
    Object_14057D210* pCapacity;   // 0x10
};
inline void DestroyRange_14059C510(Object_14057D210* pFirst, Object_14057D210* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Object_14057D210();
}
// 0x000000014059C510
void sub_000000014059C510(Vector_14059C510* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14059C510(pVector->pBegin, pVector->pEnd);
        Object_14057D210* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
