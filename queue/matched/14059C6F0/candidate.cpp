struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Object_140561100 { char aData[0xB8]; };
void sub_0000000140561100(Object_140561100* pElement);   // 0x0000000140561100
struct Vector_14059C6F0
{
    Object_140561100* pBegin;   // 0x00
    Object_140561100* pEnd;   // 0x08
    Object_140561100* pCapacity;   // 0x10
};
inline void DestroyRange_14059C6F0(Object_140561100* pFirst, Object_140561100* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140561100(pFirst);
}
// 0x000000014059C6F0
void sub_000000014059C6F0(Vector_14059C6F0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14059C6F0(pVector->pBegin, pVector->pEnd);
        Object_140561100* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
