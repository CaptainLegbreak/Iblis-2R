struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct DynArray;
void sub_000000014005CC30(DynArray* pArray);   // 0x000000014005CC30
struct D2Object141101C00Strc
{
    void* pVTable;
    void* pFirstData;
    long long nFirstSize;
    long long nFirstCapacity;
    long long nUnused20;
    long long nUnused28;
    void* pSecondData;
    long long nSecondSize;
    long long nSecondCapacity;
    char pUnused48[0x10];
    char pArray[0x20];
};

// Member teardown: the array at +0x58, then the two owned buffers (a negative capacity means not owned).
// 0x0000000141101C00
void sub_0000000141101C00(D2Object141101C00Strc* pObject)
{
    sub_000000014005CC30((DynArray*)pObject->pArray);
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
