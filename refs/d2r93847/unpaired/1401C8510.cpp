// 0x00000001401C8510  D2Client\src\Unit\Item.cpp
// Adapted from Iblis-Codex ITEM_ApplyItemStats (1.14d 0x004C0D20). D2R reads the data set from the owner, finds a
// monster's left-hand weapon through 0x1403AECF0 as well as a player's, merges with the explicit force flag (the
// fourth argument) and refreshes the owner's path velocity (0x140350B40) afterwards.
struct D2UnitStrc;
struct D2InventoryStrc;
struct D2ItemModContextStrc;
struct D2GemsTxt;
struct D2DynamicPathStrc;

struct D2ItemsTxt
{
    char _unk0x00[0xF8];
    int dwGemOffset;                                   // +0xF8
};

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int ITEMS_CheckItemTypeId(D2UnitStrc* pUnit, int nTargetType);   // 0x0000000140373890
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
const D2GemsTxt* DATATBLS_GetGemsTxtRecord(unsigned char nDataSet, int nId);   // 0x0000000140313CE0
// iblis: differs this caller zero-extends the data set byte (movzx ecx, bl), so it sees an unsigned char parameter
int sub_000000014036EA20_GetItemsTxtValue(D2UnitStrc* pItem);   // 0x000000014036EA20
// iblis: differs this caller passes the result on as an int without zero-extending it
void sub_00000001403D3670(int, D2ItemModContextStrc*, D2UnitStrc*, void*, int, int);   // 0x00000001403D3670
void sub_00000001403D61C0(D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg1, int nArg2);   // 0x00000001403D61C0
int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int nLine, const char* szFile);   // 0x000000014036E2D0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
D2InventoryStrc* sub_00000001403AECF0(D2UnitStrc* pMonster);   // 0x00000001403AECF0
D2UnitStrc* INVENTORY_GetLeftHandWeapon(D2InventoryStrc* pInventory);   // 0x0000000140387690
int sub_0000000140348510(D2UnitStrc* pUnit);   // 0x0000000140348510
void sub_00000001402F81A0(D2UnitStrc* pUnit, D2UnitStrc* pItem, int bType);   // 0x00000001402F81A0
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
void sub_0000000140350B40(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140350B40

// 0x00000001401C8510
void ITEM_ApplyItemStats(D2UnitStrc* pItem, D2UnitStrc* pUnit, int nUnused, int bForce)
{
    if (!pUnit)
    {
        return;
    }

    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    if (ITEMS_CheckItemTypeId(pItem, 0x14))
    {
#line 107 "D2Client\\src\\Unit\\Item.cpp"
        D2ItemsTxt* pItemsTxtRecord = DATATBLS_GetItemsTxtRecord(nDataSet, UNITS_GetUnitClassId(pItem, __FILE__, __LINE__));
        const D2GemsTxt* pGemsTxtRecord = DATATBLS_GetGemsTxtRecord(nDataSet, pItemsTxtRecord->dwGemOffset);
        sub_00000001403D3670(2, nullptr, pItem, (void*)pGemsTxtRecord, sub_000000014036EA20_GetItemsTxtValue(pUnit), 0);
    }
    else if (ITEMS_CheckItemTypeId(pItem, 0x4B))
    {
#line 117 "D2Client\\src\\Unit\\Item.cpp"
        D2ItemsTxt* pItemsTxtRecord = DATATBLS_GetItemsTxtRecord(nDataSet, UNITS_GetUnitClassId(pItem, __FILE__, __LINE__));
        const D2GemsTxt* pGemsTxtRecord = DATATBLS_GetGemsTxtRecord(nDataSet, pItemsTxtRecord->dwGemOffset);
        sub_00000001403D3670(5, (D2ItemModContextStrc*)pUnit, pItem, (void*)pGemsTxtRecord, sub_000000014036EA20_GetItemsTxtValue(pUnit), 0);
    }
    else
    {
        sub_00000001403D61C0(pUnit, pItem, 0, 0);
    }

#line 130 "D2Client\\src\\Unit\\Item.cpp"
    if (ITEMS_CheckItemFlag(pItem, 0x4000, __LINE__, __FILE__))
    {
        return;
    }

    const int nUnitType = UNITS_GetUnitType(pUnit);
    D2UnitStrc* pLeftHand = nullptr;
    D2InventoryStrc* pInventory = nullptr;
    if (nUnitType == 0)
    {
#line 139 "D2Client\\src\\Unit\\Item.cpp"
        pInventory = UNITS_GetInventory(pUnit, __FILE__, __LINE__);
    }
    else if (nUnitType == 1)
    {
        pInventory = sub_00000001403AECF0(pUnit);
    }

    if (pInventory)
    {
        pLeftHand = INVENTORY_GetLeftHandWeapon(pInventory);
    }

    if ((nUnitType == 0 || nUnitType == 1) && sub_0000000140348510(pUnit))
    {
        int bType = 1;
        if (pLeftHand && pItem != pLeftHand && ITEMS_CheckItemTypeId(pItem, 0x2D))
        {
            bType = 0;
        }

#line 162 "D2Client\\src\\Unit\\Item.cpp"
        if (!ITEMS_CheckItemFlag(pItem, 0x100, __LINE__, __FILE__) || bForce)
        {
            sub_00000001402F81A0(pUnit, pItem, bType);
        }
    }
    else
    {
#line 176 "D2Client\\src\\Unit\\Item.cpp"
        if (!ITEMS_CheckItemFlag(pItem, 0x100, __LINE__, __FILE__) || bForce)
        {
            sub_00000001402F81A0(pUnit, pItem, 1);
        }
    }

    if (sub_000000014034AE80(pUnit))
    {
#line 190 "D2Client\\src\\Unit\\Item.cpp"
        sub_0000000140350B40(pUnit, __FILE__, __LINE__);
    }
}
