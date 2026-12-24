struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Optional_140749500
{
    void* pData;
    long long nSize;
    long long nCapacity;
    char aStorage[56];
    bool bSet;
};

void String_1407496C0(Optional_140749500* pDest, const Optional_140749500* pSrc);   // 0x00000001407496C0
void sub_00000001407495A0(Optional_140749500* pLeft, Optional_140749500* pRight);   // 0x00000001407495A0

// 0x0000000140749500
Optional_140749500* sub_0000000140749500_Assign(Optional_140749500* pDest, const Optional_140749500* pSrc)
{
    Optional_140749500 tTemp;
    tTemp.bSet = pSrc->bSet;
    if (tTemp.bSet)
        String_1407496C0(&tTemp, pSrc);
    sub_00000001407495A0(&tTemp, pDest);
    if (tTemp.bSet && tTemp.nCapacity >= 0)
    {
        void* p = tTemp.pData;
        sub_0000000140B3AC60()->Free(p);
    }
    return pDest;
}
