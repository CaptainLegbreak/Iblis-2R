// 0x0000000140570650  D2Game\src\Skills\SkillAss.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo035_FistsOfFire_ClawsOfThunder_BladesOfIce (1.14d 0x005D35D0). D2R counts
// the hits in the used skill (+0x24) instead of the sequence frame and alternates the hand by its parity.
struct D2GameStrc;
struct D2UnitStrc;
struct D2InventoryStrc;

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
};

D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
D2UnitStrc* INVENTORY_GetItemFromBodyLoc(D2InventoryStrc* pInventory, int nBodyLoc);   // 0x00000001403886D0
int ITEMS_CanBeEquipped(D2UnitStrc* pItem);   // 0x000000014036AD20
int ITEMS_CheckItemTypeId(D2UnitStrc* pUnit, int nTargetType);   // 0x0000000140373890
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
int sub_0000000140570A70(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140570A70

// 0x0000000140570650
int sub_0000000140570650(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    const int nHits = pSkill->nParam1;
    pSkill->nParam1 = nHits + 1;

#line 290 "D2Game\\src\\Skills\\SkillAss.cpp"
    D2InventoryStrc* pInventory = UNITS_GetInventory(pUnit, __FILE__, __LINE__);
    if (pInventory)
    {
        D2UnitStrc* pRight = INVENTORY_GetItemFromBodyLoc(pInventory, 4);
        D2UnitStrc* pLeft = INVENTORY_GetItemFromBodyLoc(pInventory, 5);
        if (pRight == pLeft || !pRight || !pLeft || !ITEMS_CanBeEquipped(pRight) || !ITEMS_CanBeEquipped(pLeft) || !ITEMS_CheckItemTypeId(pRight, 45) || !ITEMS_CheckItemTypeId(pLeft, 45))
        {
            UNITS_SetUnitFlag40(pUnit, 1);
            sub_0000000140570A70(pGame, pUnit, nSkillId, nSkillLevel);
            return 1;
        }
    }

    UNITS_SetUnitFlag40(pUnit, nHits & 1);
    sub_0000000140570A70(pGame, pUnit, nSkillId, nSkillLevel);
    return 1;
}
