struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Optional_140B9B2D0
{
    void* pValue;
    bool bHas;
    Optional_140B9B2D0() : pValue(nullptr), bHas(true) {}
    explicit Optional_140B9B2D0(void* p) : pValue(p), bHas(true) {}
};
struct String_140B9B2D0
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;            // negative: not owned
    char aBuffer[16];
};
struct OptionalString_140B9B2D0
{
    String_140B9B2D0 tValue;
    bool bHas;
    OptionalString_140B9B2D0() : bHas(false) {}
    ~OptionalString_140B9B2D0()
    {
        if (bHas && tValue.nCapacity >= 0) {
            char* pMemory = tValue.pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
void sub_0000000140B9B4C0(void* pFirst, void* pSecond, Optional_140B9B2D0* pThird, OptionalString_140B9B2D0* pResult,
                          Optional_140B9B2D0* pFourth, Optional_140B9B2D0* pFifth, Optional_140B9B2D0* pSixth, void* pSeventh, bool bFlag); // 0x140B9B4C0

// 0x140B9B2D0
void sub_0000000140B9B2D0(void* pFirst, void* pSecond, void* pThird, void* pFourth, void* pUnused5, void* pUnused6, void* pSeventh)
{
    Optional_140B9B2D0 tThird(pThird);
    OptionalString_140B9B2D0 tResult;
    Optional_140B9B2D0 tFourth(pFourth);
    Optional_140B9B2D0 tFifth;
    Optional_140B9B2D0 tSixth;
    sub_0000000140B9B4C0(pFirst, pSecond, &tThird, &tResult, &tFourth, &tFifth, &tSixth, pSeventh, false);
}
