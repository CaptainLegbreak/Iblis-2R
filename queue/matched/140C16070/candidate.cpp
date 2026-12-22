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

struct String_140035890
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;            // negative: not owned
    char aBuffer[16];
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct StringView_140C16070
{
    const char* pText;
    unsigned long long nLength;
};

struct Optional_140C16070
{
    void* pValue;
    bool bHas;
    explicit Optional_140C16070(void* p)
    {
        bHas = true;
        pValue = p;
    }
};
struct OptionalString_140C16070
{
    String_140035890 tValue;
    bool bHas;
    explicit OptionalString_140C16070(const StringView_140C16070& tText)
    {
        bHas = true;
        sub_000000014005CDA0(&tValue, tText.pText, tText.nLength);
    }
    ~OptionalString_140C16070()
    {
        if (bHas && tValue.nCapacity >= 0) {
            char* pMemory = tValue.pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
void sub_0000000140C16190(void* pFirst, void* pSecond, Optional_140C16070* pThird, OptionalString_140C16070* pText,
                          Optional_140C16070* pFourth, Optional_140C16070* pFifth, Optional_140C16070* pSixth, void* pSeventh, bool bFlag); // 0x0000000140C16190

// The 0x140C15F90 wrapper's sibling: passes the text as an optional string, the fourth argument twice and the fifth
// and sixth as optionals.
// 0x0000000140C16070
void sub_0000000140C16070(void* pFirst, void* pSecond, const StringView_140C16070& tText, void* pFourth, void* pFifth, void* pSixth, void* pSeventh)
{
    Optional_140C16070 tSixth(pSixth);
    Optional_140C16070 tFifth(pFifth);
    Optional_140C16070 tFourth(pFourth);
    OptionalString_140C16070 tString(tText);
    Optional_140C16070 tThird(pFourth);
    sub_0000000140C16190(pFirst, pSecond, &tThird, &tString, &tFourth, &tFifth, &tSixth, pSeventh, false);
}
