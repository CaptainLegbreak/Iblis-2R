struct LootFilterString
{
    const char* pData;                                 // +0x00
    unsigned long long nLength;                        // +0x08
};

struct LootFilterCheckResult
{
    char* pData;                                       // +0x00
    unsigned long long nLength;                        // +0x08
    long long nCapacity;                               // +0x10, negative: the buffer is not on the heap
    char _unk0x18[0x10];
    bool bError;                                       // +0x28
};

struct LootFilterAllocator;
struct LootFilterAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(LootFilterAllocator* pAllocator, void* pBlock);   // +0x20
};
struct LootFilterAllocator
{
    const LootFilterAllocatorVTable* pVTable;
};

LootFilterCheckResult* sub_0000000140325F80_CheckName(LootFilterCheckResult* pResult, LootFilterString tName);   // 0x0000000140325F80
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

struct Control;
void sub_000000014066E0F0(Control* pControl);   // 0x000000014066E0F0
void sub_000000014066E050(Control* pControl);   // 0x000000014066E050

// The error label under the name box.
struct ErrorLabel_140CF2430
{
    char pad000[0x57A];
    bool inactive;                          // 0x57A
    char pad57B[0xA08 - 0x57B];
    char tText[0x28];                       // 0xA08
};

struct NameBox_140CF2430
{
    char pad000[0x558];
    LootFilterString tName;                 // 0x558
};

struct Screen_140CF2430
{
    char pad000[0x3E8];
    NameBox_140CF2430* pNameBox;            // 0x3E8
    ErrorLabel_140CF2430* pError;           // 0x3F0
    bool bNameValid;                        // 0x3F8
};

inline bool ShowResult(Screen_140CF2430* pThis, const LootFilterCheckResult* pResult)
{
    ErrorLabel_140CF2430* pError = pThis->pError;
    if (!pResult->bError)
    {
        pError->inactive = false;
        sub_000000014066E0F0(reinterpret_cast<Control*>(pError));
        return true;
    }
    sub_0000000140069E00(pError->tText, pResult->pData, pResult->nLength);
    pError = pThis->pError;
    pError->inactive = true;
    sub_000000014066E050(reinterpret_cast<Control*>(pError));
    return false;
}

// Checks the typed name, when the screen has its name box and error label: hides the label and marks the name valid
// when it is fine, otherwise shows the label with the reason and marks it invalid.
// 0x0000000140CF2430
void sub_0000000140CF2430(Screen_140CF2430* pThis)
{
    if (!pThis->pError || !pThis->pNameBox)
        return;
    const LootFilterString* pName = &pThis->pNameBox->tName;
    LootFilterCheckResult tResult;
    sub_0000000140325F80_CheckName(&tResult, { pName->pData, pName->nLength });
    pThis->bNameValid = ShowResult(pThis, &tResult);
    if (tResult.bError && tResult.nCapacity >= 0)
    {
        char* pData = tResult.pData;
        LootFilterAllocator* pAllocator = reinterpret_cast<LootFilterAllocator*>(sub_0000000140BB4BD0());
        pAllocator->pVTable->pfFree(pAllocator, pData);
    }
}
