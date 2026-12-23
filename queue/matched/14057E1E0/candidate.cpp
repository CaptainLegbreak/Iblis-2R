struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_14057E1E0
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
void sub_000000014057F360(Object_14057E1E0* pArray, Object_14057E1E0* pOther);   // 0x000000014057F360

// Assigns the object: drops the owned buffer and copies the rest from pFrom.
// 0x000000014057E1E0
Object_14057E1E0* sub_000000014057E1E0(Object_14057E1E0* pThis, Object_14057E1E0* pFrom)
{
    if (pThis != pFrom)
    {
        if (pThis->nCapacity >= 0)
        {
            void* pMemory = pThis->pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pThis->pData = nullptr;
        }
        sub_000000014057F360(pThis, pFrom);
    }
    pThis->nA = pFrom->nA;
    pThis->nB = pFrom->nB;
    pThis->nC = pFrom->nC;
    pThis->nD = pFrom->nD;
    return pThis;
}
