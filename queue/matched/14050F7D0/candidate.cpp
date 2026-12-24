struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_140510950
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10 (negative: storage not owned)
    char pad18[0x78 - 0x18];
    int nA;                                 // 0x78
    int nB;                                 // 0x7C
    int nC;                                 // 0x80
    int nD;                                 // 0x84
};
void sub_0000000140510950(Array_140510950* pArray, Array_140510950* pOther);   // 0x0000000140510950

// Assigns the object: drops the owned buffer and copies the rest from pFrom.
// 0x000000014050F7D0
Array_140510950* sub_000000014050F7D0(Array_140510950* pThis, Array_140510950* pFrom)
{
    if (pThis != pFrom)
    {
        if (pThis->nCapacity >= 0)
        {
            void* pMemory = pThis->pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pThis->pData = nullptr;
        }
        sub_0000000140510950(pThis, pFrom);
    }
    pThis->nA = pFrom->nA;
    pThis->nB = pFrom->nB;
    pThis->nC = pFrom->nC;
    pThis->nD = pFrom->nD;
    return pThis;
}
