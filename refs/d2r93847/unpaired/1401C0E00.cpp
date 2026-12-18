// 0x00000001401C0E00  D2Client\src\UI\LootFilter.cpp
// D2R-only (loot filter). Renames the profile at an index (0x108 bytes each): the body of 0x1401C1070 inlined,
// with the index also handed to the name check; an index past the end fails a verification.
#include "D2Assert.h"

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
    char _unk0x18[0x108 - 0x18];
};

struct LootFilterNamedArray
{
    LootFilterNamed* pItems;                           // +0x00
    unsigned long long nCount;                         // +0x08
};

struct LootFilterNameArg
{
    const char* pData;                                 // +0x00
    unsigned long long nLength;                        // +0x08
    unsigned long long nIndex;                         // +0x10
};

LootFilterCheckResult* sub_000000014046BC50_CheckName(LootFilterCheckResult* pResult, const LootFilterNameArg* pName);   // 0x000000014046BC50
LootFilterAllocator* FOG_GetAllocator();   // 0x00000001412063C0
void sub_0000000140080CF0_Assign(LootFilterString* pString, const char* pData, unsigned long long nLength);   // 0x0000000140080CF0

inline bool LOOTFILTER_SetName(LootFilterNamed* pNamed, const LootFilterString* pName, unsigned long long nIndex)
{
    bool bResult = false;
    LootFilterNameArg tArg = { pName->pData, pName->nLength, nIndex };
    LootFilterCheckResult tResult;
    const bool bError = sub_000000014046BC50_CheckName(&tResult, &tArg)->bError;
    if (tResult.bError && tResult.nCapacity >= 0)
    {
        char* pData = tResult.pData;
        LootFilterAllocator* pAllocator = FOG_GetAllocator();
        pAllocator->pVTable->pfFree(pAllocator, pData);
    }
    tResult.bError = false;

    if (!bError)
    {
        sub_0000000140080CF0_Assign(&pNamed->tName, pName->pData, pName->nLength);
        bResult = true;
    }

    return bResult;
}

// 0x00000001401C0E00
bool sub_00000001401C0E00_SetNameAt(LootFilterNamedArray* pArray, unsigned long long nIndex, const LootFilterString* pName)
{
#line 363 "D2Client\\src\\UI\\LootFilter.cpp"
    D2_VERIFY(nIndex < pArray->nCount, false);

    return LOOTFILTER_SetName(&pArray->pItems[nIndex], pName, nIndex);
}
