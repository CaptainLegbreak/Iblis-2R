struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Element_1408B80E0
{
    char unk0x00[0x38];
};
struct Vector_1408B80E0
{
    Element_1408B80E0* pBegin;   // 0x00
    Element_1408B80E0* pEnd;   // 0x08
    Element_1408B80E0* pCapacity;   // 0x10
};
// 0x00000001408B80E0
void sub_00000001408B80E0(Vector_1408B80E0* pVector, Element_1408B80E0* pStorage, unsigned __int64 nSize, unsigned __int64 nCapacity)
{
    Element_1408B80E0* pOld = pVector->pBegin;
    if (pOld)
        sub_00000001406DC3E0()->Free(pOld);
    pVector->pBegin = pStorage;
    pVector->pEnd = pStorage + nSize;
    pVector->pCapacity = pStorage + nCapacity;
}
