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

LootFilterCheckResult* sub_00000001402DCA90_CheckName(LootFilterCheckResult* pResult, LootFilterString tName);   // 0x00000001402DCA90
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct Control;
void sub_00000001405FE7B0(Control* pControl);   // 0x00000001405FE7B0
void sub_00000001405FE710(Control* pControl);   // 0x00000001405FE710

// The error label under the name box.
struct ErrorLabel_140C742B0
{
    char pad000[0x57A];
    bool bShown;                            // 0x57A
    char pad57B[0xA08 - 0x57B];
    char tText[0x28];                       // 0xA08
};

struct NameBox_140C742B0
{
    char pad000[0x558];
    LootFilterString tName;                 // 0x558
};

struct Screen_140C742B0
{
    char pad000[0x1B8];
    NameBox_140C742B0* pNameBox;            // 0x1B8
    ErrorLabel_140C742B0* pError;           // 0x1C0
};

// Checks the typed name: hides the error label when it is fine, otherwise shows the label with the reason.
// 0x0000000140C742B0
void sub_0000000140C742B0(Screen_140C742B0* pThis)
{
    const LootFilterString* pName = &pThis->pNameBox->tName;
    LootFilterCheckResult tResult;
    sub_00000001402DCA90_CheckName(&tResult, { pName->pData, pName->nLength });
    ErrorLabel_140C742B0* pError = pThis->pError;
    if (!tResult.bError)
    {
        pError->bShown = false;
        sub_00000001405FE7B0(reinterpret_cast<Control*>(pError));
    }
    else
    {
        pError->bShown = true;
        sub_00000001405FE710(reinterpret_cast<Control*>(pError));
        ((String_1400357E0*)(pThis->pError->tText))->assign(tResult.pData, tResult.nLength);
    }
    if (tResult.bError && tResult.nCapacity >= 0)
    {
        char* pData = tResult.pData;
        LootFilterAllocator* pAllocator = reinterpret_cast<LootFilterAllocator*>(sub_0000000140B3AC60());
        pAllocator->pVTable->pfFree(pAllocator, pData);
    }
}
