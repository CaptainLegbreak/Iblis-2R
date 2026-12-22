struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Optional_1407B91B0
{
    void* pData;
    long long nSize;
    long long nCapacity;
    char aStorage[56];
    bool bSet;
};

void sub_00000001407B9370(Optional_1407B91B0* pDest, const Optional_1407B91B0* pSrc);   // 0x00000001407B9370
void sub_00000001407B9250(Optional_1407B91B0* pLeft, Optional_1407B91B0* pRight);   // 0x00000001407B9250

// 0x00000001407B91B0
Optional_1407B91B0* sub_00000001407B91B0_Assign(Optional_1407B91B0* pDest, const Optional_1407B91B0* pSrc)
{
    Optional_1407B91B0 tTemp;
    tTemp.bSet = pSrc->bSet;
    if (tTemp.bSet)
        sub_00000001407B9370(&tTemp, pSrc);
    sub_00000001407B9250(&tTemp, pDest);
    if (tTemp.bSet && tTemp.nCapacity >= 0)
    {
        void* p = tTemp.pData;
        sub_0000000140BB4BD0()->Free(p);
    }
    return pDest;
}
