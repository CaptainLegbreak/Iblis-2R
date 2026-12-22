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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Optional_140C15F90
{
    void* pValue;
    bool bHas;
    Optional_140C15F90() : pValue(nullptr), bHas(true) {}
    explicit Optional_140C15F90(void* p) : pValue(p), bHas(true) {}
};
struct String_140C15F90
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;            // negative: not owned
    char aBuffer[16];
};
struct OptionalString_140C15F90
{
    String_140C15F90 tValue;
    bool bHas;
    OptionalString_140C15F90() : bHas(false) {}
    ~OptionalString_140C15F90()
    {
        if (bHas && tValue.nCapacity >= 0) {
            char* pMemory = tValue.pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
void sub_0000000140C16190(void* pFirst, void* pSecond, Optional_140C15F90* pThird, OptionalString_140C15F90* pResult,
                          Optional_140C15F90* pFourth, Optional_140C15F90* pFifth, Optional_140C15F90* pSixth, void* pSeventh, bool bFlag); // 0x140C16190

// 0x140C15F90
void sub_0000000140C15F90(void* pFirst, void* pSecond, void* pThird, void* pFourth, void* pUnused5, void* pUnused6, void* pSeventh)
{
    Optional_140C15F90 tThird(pThird);
    OptionalString_140C15F90 tResult;
    Optional_140C15F90 tFourth(pFourth);
    Optional_140C15F90 tFifth;
    Optional_140C15F90 tSixth;
    sub_0000000140C16190(pFirst, pSecond, &tThird, &tResult, &tFourth, &tFifth, &tSixth, pSeventh, false);
}
