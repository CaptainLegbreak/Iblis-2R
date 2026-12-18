// 0x00000001401954E0  Source/D2Client/Engine/GfxUtil.cpp
// GFXUTIL_GetCompTransparency. Adapted from Iblis-Codex's GFXUTIL_GetCompTransparency (1.14d 0x004DB360,
// Source/D2Client/ENGINE/GfxUtil.cpp); the inventory lookup of the last part is Engine.h's inline.

struct D2InventoryStrc;
struct D2UnitStrc;

struct D2ItemsTxt
{
    char _unk0x000[0x13C];
    unsigned char nTransparent;                      // +0x13C
    unsigned char nTransTbl;                         // +0x13D
};

#define STAT_FADE 181

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
int sub_0000000140152940(D2UnitStrc* pUnit);   // 0x0000000140152940
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
D2UnitStrc* INVENTORY_GetFirstItem(const D2InventoryStrc* pInventory);   // 0x0000000140388C10
D2UnitStrc* sub_000000014038AAB0(D2UnitStrc* pItem);   // 0x000000014038AAB0
D2UnitStrc* sub_000000014038ABA0(D2UnitStrc* pItem);   // 0x000000014038ABA0
int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int nLine, const char* szFile);   // 0x000000014036E2D0
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
int sub_000000014034FB00(D2UnitStrc* pUnit, int nFlag);   // 0x000000014034FB00
int STATES_CheckStateMaskOnUnit(D2UnitStrc* pUnit, int nStateMask);   // 0x0000000140336280
D2UnitStrc* CUNIT_GetOwnerUnit(D2UnitStrc* pUnit);   // 0x000000014009A7B0
D2UnitStrc* INVENTORY_GetCompositItem(D2InventoryStrc* pInventory, unsigned char nComponent);   // 0x00000001403885E0

// Engine.h's inventory lookup: a shapeshifted unit with state mask 0x26 shows its owner's inventory.
inline D2InventoryStrc* CLIENT_GetDisplayInventory(D2UnitStrc* pUnit)
{
    if (!sub_000000014034FB00(pUnit, 8))
    {
        return UNITS_GetInventory(pUnit, "D2Client\\include\\D2Client\\Engine.h", 360);
    }

    if (STATES_CheckStateMaskOnUnit(pUnit, 0x26))
    {
        D2UnitStrc* pOwner = CUNIT_GetOwnerUnit(pUnit);
        if (pOwner)
        {
            return UNITS_GetInventory(pOwner, "D2Client\\include\\D2Client\\Engine.h", 372);
        }
    }

    return UNITS_GetInventory(pUnit, "D2Client\\include\\D2Client\\Engine.h", 379);
}

// 0x00000001401954E0
int GFXUTIL_GetCompTransparency(D2UnitStrc* pUnit, unsigned char nComponent, int* pOut, int nItemId)
{
    const int nType = sub_0000000140152940(pUnit);
    switch (nType)
    {
    case 1:
    {
        const int nStat = STATLIST_UnitGetStatValue(pUnit, STAT_FADE, 0);
        if (nStat <= 0)
            break;
        if (nStat > 0xF)
        {
            D2InventoryStrc* pInventory = UNITS_GetInventory(pUnit, "D2Client\\src\\Engine\\GfxUtil.cpp", 0x600);
            if (!pInventory)
                return 0;
            for (D2UnitStrc* pItem = INVENTORY_GetFirstItem(pInventory); pItem; pItem = sub_000000014038ABA0(pItem))
            {
                D2UnitStrc* pChecked = sub_000000014038AAB0(pItem);
                if (pChecked && ITEMS_CheckItemFlag(pChecked, 0x400000, 0x608, "D2Client\\src\\Engine\\GfxUtil.cpp"))
                {
                    *pOut = 1;
                    return 1;
                }
            }
            return 0;
        }
        *pOut = 1;
        return 1;
    }
    case 0:
        if (STATLIST_UnitGetStatValue(pUnit, STAT_FADE, 0))
        {
            *pOut = 1;
            return 1;
        }
        break;
    }

    if (nItemId != -1)
    {
        D2ItemsTxt* pTxt = DATATBLS_GetItemsTxtRecord(UNITS_GetDataSet(pUnit), nItemId);
        if (pTxt && pTxt->nTransparent)
        {
            *pOut = pTxt->nTransTbl;
            return 1;
        }
    }

    if (nType)
        return 0;

    D2InventoryStrc* pInventory = CLIENT_GetDisplayInventory(pUnit);
    if (!pInventory)
        return 0;

    switch (nComponent)
    {
    case 7:
    {
        D2UnitStrc* pItem = INVENTORY_GetCompositItem(pInventory, 7);
        if (pItem && ITEMS_CheckItemFlag(pItem, 0x400000, 0x649, "D2Client\\src\\Engine\\GfxUtil.cpp"))
        {
            *pOut = 2;
            return 1;
        }
        break;
    }
    case 6:
    {
        D2UnitStrc* pItem = INVENTORY_GetCompositItem(pInventory, 6);
        if (pItem && ITEMS_CheckItemFlag(pItem, 0x400000, 0x63E, "D2Client\\src\\Engine\\GfxUtil.cpp"))
        {
            *pOut = 1;
            return 1;
        }
        break;
    }
    case 5:
    {
        D2UnitStrc* pItem = INVENTORY_GetCompositItem(pInventory, 5);
        if (pItem && ITEMS_CheckItemFlag(pItem, 0x400000, 0x633, "D2Client\\src\\Engine\\GfxUtil.cpp"))
        {
            *pOut = 1;
            return 1;
        }
        break;
    }
    }

    return 0;
}
