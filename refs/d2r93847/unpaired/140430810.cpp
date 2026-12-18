// Based on Iblis-Codex SKILLS_SrvDo005_LeftHandThrow (Skills.cpp) and D2MOO (MIT).
// D2R (patch 2.4 Throwing Mastery) adds two weapon bonuses (0x14033DEB0) to the thrown missile as stats 19 and 25,
// and passes the cast id to the missile creators.

struct D2GameStrc;
struct D2UnitStrc;
struct D2InventoryStrc;

D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
int sub_0000000140385D20(D2InventoryStrc* pInventory, D2UnitStrc** ppWeapon, int* pBodyLoc, int* pIsLeftHandItem);   // 0x0000000140385D20
D2UnitStrc* INVENTORY_GetItemFromBodyLoc(D2InventoryStrc* pInventory, int nBodyLoc);   // 0x00000001403886D0
int ITEMS_IsThrowable(D2UnitStrc* pUnit);   // 0x0000000140374710
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5C60
int sub_000000014033DEB0(D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg3, int nArg4, void* pArg5);   // 0x000000014033DEB0
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
int ITEMS_GetMissileType(D2UnitStrc* pItem);   // 0x0000000140371B60
int ITEMS_CheckItemTypeId(D2UnitStrc* pUnit, int nTargetType);   // 0x0000000140373890
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
D2UnitStrc* sub_0000000140432F90(D2GameStrc* pGame, int nMissileId, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nCastId, int nX, int nY, int nOffsetX, int nOffsetY, int a11);   // 0x0000000140432F90
D2UnitStrc* sub_00000001404333F0(D2GameStrc* pGame, int nMissileId, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nCastId, int nX, int nY, int nOffsetX, int nOffsetY, int a11);   // 0x00000001404333F0
void sub_00000001402F34F0(D2UnitStrc* pUnit, int nStatId, int nValue, int nLayer);   // 0x00000001402F34F0

// 0x0000000140430810
int SKILLS_SrvDo005_LeftHandThrow(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
#line 2648 "D2Game\\src\\Skills\\Skills.cpp"
    D2InventoryStrc* pInventory = UNITS_GetInventory(pUnit, __FILE__, __LINE__);
    if (!pInventory)
    {
        return 0;
    }

    D2UnitStrc* pWeapon = nullptr;
    int nBodyLoc;
    int bIsLeftHandItem;
    if (sub_0000000140385D20(pInventory, &pWeapon, &nBodyLoc, &bIsLeftHandItem))
    {
        if (bIsLeftHandItem)
        {
            pWeapon = INVENTORY_GetItemFromBodyLoc(pInventory, nBodyLoc == 5 ? 4 : 5);
        }

        if (!ITEMS_IsThrowable(pWeapon) && !STATLIST_UnitGetItemStatOrSkillStatValue(pWeapon, 125, 0))
        {
            return 0;
        }
    }

    if (!pWeapon)
    {
        return 0;
    }

    const int nToHitBonus = sub_000000014033DEB0(pUnit, pWeapon, 0, 0, nullptr);
    const int nDamageBonus = sub_000000014033DEB0(pUnit, pWeapon, 0, 1, nullptr);
    UNITS_SetUnitFlag40(pUnit, 1);
    const int nMissileType = ITEMS_GetMissileType(pWeapon);

    D2UnitStrc* pMissile;
    if (ITEMS_CheckItemTypeId(pWeapon, 38))
    {
        pMissile = sub_0000000140432F90(pGame, nMissileType, pUnit, nSkillId, nSkillLevel, GetUnitCastId(pUnit), 0, 0, 0, 0, 1);
    }
    else
    {
        pMissile = sub_00000001404333F0(pGame, nMissileType, pUnit, nSkillId, nSkillLevel, GetUnitCastId(pUnit), 0, 0, 0, 0, 1);
    }

    if (pMissile)
    {
        sub_00000001402F34F0(pMissile, 19, nToHitBonus, 0);
        sub_00000001402F34F0(pMissile, 25, nDamageBonus, 0);
    }

    return 1;
}
