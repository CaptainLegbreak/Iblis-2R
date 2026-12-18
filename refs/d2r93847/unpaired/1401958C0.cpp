// 0x00000001401958C0  Source/D2Client/Engine/GfxUtil.cpp
// Adapted from Iblis-Codex's GFXUTIL_GetWeaponClassToken (1.14d, Source/D2Client/Engine/GfxUtil.cpp).

#include "D2Assert.h"

struct D2UnitStrc;
struct D2InventoryStrc;

struct D2ItemsTxt
{
    char _unk0x00[0x80];
    unsigned int dwCode;                             // +0x80
    char _unk0x84[0xC];
    unsigned int dwAltCode2;                         // +0x90
};

int sub_000000014034FB00_TestFlag(D2UnitStrc* pUnit, int nFlag);   // 0x000000014034FB00
int STATES_CheckStateMaskOnUnit(D2UnitStrc* pUnit, int nStateMask);   // 0x0000000140336280
D2UnitStrc* CUNIT_GetOwnerUnit(D2UnitStrc* pUnit);   // 0x000000014009A7B0
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
int COMPOSIT_GetWeaponClassId(D2UnitStrc* pUnit, D2InventoryStrc* pInventory, int* pWeaponClassId, int nAnimMode, int bUseConvertedMode);   // 0x00000001403B6E00
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2UnitStrc* INVENTORY_GetCompositItem(D2InventoryStrc* pInventory, unsigned char nComponent);   // 0x00000001403885E0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
int sub_0000000140385BE0_FindHandItem(D2InventoryStrc* pInventory, D2UnitStrc** ppItem);   // 0x0000000140385BE0

static __forceinline D2InventoryStrc* CLIENT_GetUnitInventory(D2UnitStrc* pUnit)
{
    if (!sub_000000014034FB00_TestFlag(pUnit, 8))
    {
#line 360 "D2Client\\include\\D2Client\\Engine.h"
        return UNITS_GetInventory(pUnit, __FILE__, __LINE__);
    }

    if (STATES_CheckStateMaskOnUnit(pUnit, 0x26))
    {
        D2UnitStrc* pOwner = CUNIT_GetOwnerUnit(pUnit);
        if (pOwner)
        {
#line 372 "D2Client\\include\\D2Client\\Engine.h"
            return UNITS_GetInventory(pOwner, __FILE__, __LINE__);
        }
    }

#line 379 "D2Client\\include\\D2Client\\Engine.h"
    return UNITS_GetInventory(pUnit, __FILE__, __LINE__);
}

// 0x00000001401958C0
unsigned int GFXUTIL_GetWeaponClassToken(D2UnitStrc* pUnit, unsigned char nComponent)
{
    if (nComponent >= 0x10)
    {
        return 0x2074696C;
    }

    D2InventoryStrc* pInventory = CLIENT_GetUnitInventory(pUnit);
    int nWeaponClassId;
    const int nWeaponClass = COMPOSIT_GetWeaponClassId(pUnit, pInventory, &nWeaponClassId, -1, 1);
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    if (nWeaponClass == 0x20776278)
    {
        if (nComponent == 5 || nComponent == 6)
        {
            D2UnitStrc* pItem = INVENTORY_GetCompositItem(pInventory, 5);
            if (!pItem)
            {
                return 0x2074696C;
            }

#line 517 "D2Client\\src\\Engine\\GfxUtil.cpp"
            const D2ItemsTxt* pItemsTxtRecord = DATATBLS_GetItemsTxtRecord(nDataSet, UNITS_GetUnitClassId(pItem, __FILE__, __LINE__));
            if (!pItemsTxtRecord)
            {
                return 0x2074696C;
            }

            const unsigned int dwAltCode = pItemsTxtRecord->dwAltCode2;
            return dwAltCode ? dwAltCode : pItemsTxtRecord->dwCode;
        }
    }
    else if (nWeaponClass == 0x20776F62 && nComponent == 5)
    {
        return 0x2074696C;
    }

    if (nComponent == 7 && STATES_CheckState(pUnit, 101) && sub_0000000140385BE0_FindHandItem(pInventory, nullptr))
    {
        return 0x20687368;
    }

    return 0;
}
