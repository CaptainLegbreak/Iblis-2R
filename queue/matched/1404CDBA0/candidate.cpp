struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct EntryArray_1404D4D50;
void sub_00000001404D4D50(EntryArray_1404D4D50* pArray);   // 0x00000001404D4D50
struct D2Object1404CDBA0Strc
{
    void* pFirstData;
    long long nFirstSize;
    long long nFirstCapacity;
    char pUnused18[0x40];
    void* pSecondData;
    long long nSecondSize;
    long long nSecondCapacity;
    char pUnused70[0xA0];
    char pMember[0x10];
};

// Member teardown: the member at +0x110, then the two owned buffers (a negative capacity means not owned).
// 0x00000001404CDBA0
void sub_00000001404CDBA0(D2Object1404CDBA0Strc* pObject)
{
    sub_00000001404D4D50((EntryArray_1404D4D50*)pObject->pMember);
    if (pObject->nSecondCapacity >= 0)
    {
        void* pData = pObject->pSecondData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    if (pObject->nFirstCapacity >= 0)
    {
        void* pData = pObject->pFirstData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}
