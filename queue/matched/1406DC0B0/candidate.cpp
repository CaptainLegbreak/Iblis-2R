struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Element_1406DC0B0
{
    void* pKey;                             // 0x00
    void (*pfnRelease)(void* pData);        // 0x08
    void* pData;                            // 0x10
    char unk0x18[0x30 - 0x18];
};
struct Vector_1406DC0B0
{
    Element_1406DC0B0* pBegin;   // 0x00
    Element_1406DC0B0* pEnd;   // 0x08
    Element_1406DC0B0* pCapacity;   // 0x10
};
inline void DestroyRange_1406DC0B0(Element_1406DC0B0* pFirst, Element_1406DC0B0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        if (pFirst->pData)
            pFirst->pfnRelease(pFirst->pData);
}
// 0x00000001406DC0B0
void sub_00000001406DC0B0(Vector_1406DC0B0* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_1406DC0B0(pVector->pBegin, pVector->pEnd);
        Element_1406DC0B0* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
