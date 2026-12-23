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
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

struct Control;
void sub_000000014066E0F0(Control* pControl);   // 0x000000014066E0F0
void sub_000000014066E050(Control* pControl);   // 0x000000014066E050

// The error label under the name box.
struct ErrorLabel_140CF7050
{
    char pad000[0x57A];
    bool bShown;                            // 0x57A
    char pad57B[0xA08 - 0x57B];
    char tText[0x28];                       // 0xA08
};

struct NameBox_140CF7050
{
    char pad000[0x558];
    LootFilterString tName;                 // 0x558
};

struct Screen_140CF7050
{
    char pad000[0x1B8];
    NameBox_140CF7050* pNameBox;            // 0x1B8
    ErrorLabel_140CF7050* pError;           // 0x1C0
};

// Checks the typed name: hides the error label when it is fine, otherwise shows the label with the reason.
// 0x0000000140CF7050
void sub_0000000140CF7050(Screen_140CF7050* pThis)
{
    const LootFilterString* pName = &pThis->pNameBox->tName;
    LootFilterCheckResult tResult;
    sub_0000000140325F80_CheckName(&tResult, { pName->pData, pName->nLength });
    ErrorLabel_140CF7050* pError = pThis->pError;
    if (!tResult.bError)
    {
        pError->bShown = false;
        sub_000000014066E0F0(reinterpret_cast<Control*>(pError));
    }
    else
    {
        pError->bShown = true;
        sub_000000014066E050(reinterpret_cast<Control*>(pError));
        ((String_140035890*)(pThis->pError->tText))->assign(tResult.pData, tResult.nLength);
    }
    if (tResult.bError && tResult.nCapacity >= 0)
    {
        char* pData = tResult.pData;
        LootFilterAllocator* pAllocator = reinterpret_cast<LootFilterAllocator*>(sub_0000000140BB4BD0());
        pAllocator->pVTable->pfFree(pAllocator, pData);
    }
}
