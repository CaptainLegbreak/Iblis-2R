struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Owner { char aData[0xD0]; };
void sub_000000014057CEA0(Owner*self);   // 0x000000014057CEA0
struct Vector_14059C4A0
{
    Owner* pBegin;   // 0x00
    Owner* pEnd;   // 0x08
    Owner* pCapacity;   // 0x10
};
inline void DestroyRange_14059C4A0(Owner* pFirst, Owner* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_000000014057CEA0(pFirst);
}
// 0x000000014059C4A0
void sub_000000014059C4A0(Vector_14059C4A0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14059C4A0(pVector->pBegin, pVector->pEnd);
        Owner* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
