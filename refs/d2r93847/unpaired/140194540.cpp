// 0x0000000140194540  Source/D2Client/Engine/GfxUtil.cpp
// Based on Iblis-Codex GFXUTIL_GetArmorComponents (Source/D2Client/ENGINE/GfxUtil.cpp): the six armor graphics
// components of the body armor (body location 3) from items.txt, or zeros when skipped or unequippable. D2R reads the
// item's own data set and class.
struct D2UnitStrc;
struct D2InventoryStrc;

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct D2ItemsTxt
{
    unsigned char pad0x000[0x125];
    unsigned char nArmorComp[6];                     // +0x125
};

D2UnitStrc* INVENTORY_GetItemFromBodyLoc(D2InventoryStrc* pInventory, int nBodyLoc);   // 0x00000001403886D0
int ITEMS_CanBeEquipped(D2UnitStrc* pItem);   // 0x000000014036AD20
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataSet, int nItemId); // 0x0000000140314110

// 0x0000000140194540
void GFXUTIL_GetArmorComponents(D2UnitStrc* pUnit, D2InventoryStrc* pInventory, int bSkip, unsigned char* pComponents)
{
    if (!pInventory)
    {
        return;
    }

    D2UnitStrc* pItem = INVENTORY_GetItemFromBodyLoc(pInventory, 3);
    if (!bSkip && ITEMS_CanBeEquipped(pItem))
    {
#line 257 "D2Client\\src\\Engine\\GfxUtil.cpp"
        const int nClassId = UNITS_GetUnitClassId(pItem, __FILE__, __LINE__);
        const unsigned char nDataSet = UNITS_GetDataSet(pItem);
        const D2ItemsTxt* pItemsTxtRecord = DATATBLS_GetItemsTxtRecord(nDataSet, nClassId);
        if (!pItemsTxtRecord)
        {
            return;
        }

        pComponents[0] = pItemsTxtRecord->nArmorComp[0];
        pComponents[1] = pItemsTxtRecord->nArmorComp[1];
        pComponents[2] = pItemsTxtRecord->nArmorComp[2];
        pComponents[3] = pItemsTxtRecord->nArmorComp[3];
        pComponents[4] = pItemsTxtRecord->nArmorComp[4];
        pComponents[5] = pItemsTxtRecord->nArmorComp[5];
        return;
    }

    memset(pComponents, 0, 6);
}
