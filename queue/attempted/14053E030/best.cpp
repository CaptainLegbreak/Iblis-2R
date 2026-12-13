struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Vector_14053E030
{
    int* pBegin;   // 0x00
    int* pEnd;   // 0x08
    int* pCapacity;   // 0x10
};
// 0x000000014053E030
void sub_000000014053E030(Vector_14053E030* pVector, int* pStorage, __int64 nCount, __int64 nCapacity)
{
    int* pOld = pVector->pBegin;
    if (pOld)
        sub_00000001406DC3E0()->Free(pOld);
    pVector->pBegin = pStorage;
    pVector->pEnd = pStorage + nCount;
    pVector->pCapacity = pStorage + nCapacity;
}
