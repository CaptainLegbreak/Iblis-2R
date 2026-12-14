struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1408391A0
{
    char aData[0x88];
};

struct Vector_1408391A0
{
    Element_1408391A0* pBegin;             // 0x00
    Element_1408391A0* pEnd;               // 0x08
    Element_1408391A0* pCapacity;          // 0x10
};

// Replaces the vector's storage: frees the old block, then points it at pStorage with nSize elements
// used of nCapacity.
// 0x1408391A0
void sub_00000001408391A0(Vector_1408391A0* pVector, Element_1408391A0* pStorage, long long nSize, long long nCapacity)
{
    Element_1408391A0* pOld = pVector->pBegin;
    if (pOld)
        sub_00000001406DC3E0()->Free(pOld);
    pVector->pBegin = pStorage;
    pVector->pEnd = pStorage + nSize;
    pVector->pCapacity = pStorage + nCapacity;
}
