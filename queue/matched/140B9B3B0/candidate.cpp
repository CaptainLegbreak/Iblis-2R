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

struct String_1400357E0
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;            // negative: not owned
    char aBuffer[16];
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct StringView_140B9B3B0
{
    const char* pText;
    unsigned long long nLength;
};

struct Optional_140B9B3B0
{
    void* pValue;
    bool bHas;
    Optional_140B9B3B0() { bHas = false; }
    explicit Optional_140B9B3B0(void* p)
    {
        bHas = true;
        pValue = p;
    }
};
struct OptionalString_140B9B3B0
{
    String_1400357E0 tValue;
    bool bHas;
    explicit OptionalString_140B9B3B0(const StringView_140B9B3B0& tText)
    {
        bHas = true;
        sub_000000014005CDB0(&tValue, tText.pText, tText.nLength);
    }
    ~OptionalString_140B9B3B0()
    {
        if (bHas && tValue.nCapacity >= 0) {
            char* pMemory = tValue.pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
void sub_0000000140B9B4C0(void* pFirst, void* pSecond, Optional_140B9B3B0* pThird, OptionalString_140B9B3B0* pText,
                          Optional_140B9B3B0* pFourth, Optional_140B9B3B0* pFifth, Optional_140B9B3B0* pSixth, void* pSeventh, bool bFlag); // 0x0000000140B9B4C0

// The 0x140B9B2D0 wrapper's sibling: passes no value for the third, the text as an optional string and the fourth,
// fifth and sixth arguments as optionals.
// 0x0000000140B9B3B0
void sub_0000000140B9B3B0(void* pFirst, void* pSecond, const StringView_140B9B3B0& tText, void* pFourth, void* pFifth, void* pSixth, void* pSeventh)
{
    Optional_140B9B3B0 tSixth(pSixth);
    Optional_140B9B3B0 tFifth(pFifth);
    Optional_140B9B3B0 tFourth(pFourth);
    OptionalString_140B9B3B0 tString(tText);
    Optional_140B9B3B0 tThird;
    sub_0000000140B9B4C0(pFirst, pSecond, &tThird, &tString, &tFourth, &tFifth, &tSixth, pSeventh, false);
}
