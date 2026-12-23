// Ported from D2R 93847 0x00000001401C1070 by tools/port93847.py (pair: same code, exact). The 93847 comments below are kept.
// 0x000000014013ECD0  D2Client\src\UI\LootFilter.cpp
// D2R-only (loot filter). Like 0x1401C0FD0: checks a name (passed by value) with 0x14046BC50; when the check reports
// no error, stores the name in the string at +0x08 and returns true. The result's error string is freed here.

struct LootFilterString
{
    const char* pData;                                 // +0x00
    unsigned long long nLength;                        // +0x08
};

struct LootFilterCheckResult
{
    char* pData;                                       // +0x00
    char _unk0x08[0x08];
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

struct LootFilterNamed
{
    char _unk0x00[0x08];
    LootFilterString tName;                            // +0x08
};

LootFilterCheckResult* sub_0000000140325F80_CheckName(LootFilterCheckResult* pResult, LootFilterString tName);   // 0x0000000140325F80
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

// 0x000000014013ECD0
bool sub_000000014013ECD0_SetName(LootFilterNamed* pNamed, const LootFilterString* pName)
{
    LootFilterCheckResult tResult;
    const bool bError = sub_0000000140325F80_CheckName(&tResult, { pName->pData, pName->nLength })->bError;
    if (tResult.bError && tResult.nCapacity >= 0)
    {
        char* pData = tResult.pData;
        LootFilterAllocator* pAllocator = reinterpret_cast<LootFilterAllocator*>(sub_0000000140BB4BD0());
        pAllocator->pVTable->pfFree(pAllocator, pData);
    }

    if (!bError)
    {
        ((String_140035890*)(&pNamed->tName))->assign(pName->pData, pName->nLength);
        return true;
    }

    return false;
}
