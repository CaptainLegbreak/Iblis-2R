struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Vector_1406F6320
{
    void** pBegin;                          // 0x00
    void** pEnd;                            // 0x08
    void** pCapacity;                       // 0x10
};

// Frees the vector's old storage of pointers and takes the new storage with the given size and capacity.
// 0x00000001406F6320
void sub_00000001406F6320(Vector_1406F6320* pVector, void** pStorage, unsigned long long nSize, unsigned long long nCapacity)
{
    void** pOld = pVector->pBegin;
    if (pOld)
        sub_00000001406DC3E0()->Free(pOld);
    pVector->pBegin = pStorage;
    pVector->pEnd = pStorage + nSize;
    pVector->pCapacity = pStorage + nCapacity;
}
