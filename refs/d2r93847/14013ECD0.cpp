// 0x00000001401C1070  D2Client\src\UI\LootFilter.cpp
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

LootFilterCheckResult* sub_000000014046BC50_CheckName(LootFilterCheckResult* pResult, LootFilterString tName);   // 0x000000014046BC50
LootFilterAllocator* FOG_GetAllocator();   // 0x00000001412063C0
void sub_0000000140080CF0_Assign(LootFilterString* pString, const char* pData, unsigned long long nLength);   // 0x0000000140080CF0

// 0x00000001401C1070
bool sub_00000001401C1070_SetName(LootFilterNamed* pNamed, const LootFilterString* pName)
{
    LootFilterCheckResult tResult;
    const bool bError = sub_000000014046BC50_CheckName(&tResult, { pName->pData, pName->nLength })->bError;
    if (tResult.bError && tResult.nCapacity >= 0)
    {
        char* pData = tResult.pData;
        LootFilterAllocator* pAllocator = FOG_GetAllocator();
        pAllocator->pVTable->pfFree(pAllocator, pData);
    }

    if (!bError)
    {
        sub_0000000140080CF0_Assign(&pNamed->tName, pName->pData, pName->nLength);
        return true;
    }

    return false;
}
