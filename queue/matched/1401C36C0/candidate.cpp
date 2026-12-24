// After Iblis-Codex's SKILLDESC_SkillDescAttackRatingMain (1.14d, Source/D2Client/UI/SkillDesc.cpp): the attack rating
// of a skill, with the left-hand weapon if the unit has an inventory.
struct D2UnitStrc;
struct D2SkillStrc;
struct D2InventoryStrc;
D2InventoryStrc* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs the same objects, seen through the types this unit names
D2UnitStrc* INVENTORY_GetLeftHandWeapon(D2InventoryStrc* pInventory);   // 0x000000014023FBB0
// iblis: differs the same objects, seen through the types this unit names
void SKILLDESC_GetAttackRatingValues(D2UnitStrc* pUnit, int* pValue, int* pColor, int nLevel, D2SkillStrc* pSkill, D2UnitStrc* pItem);   // 0x00000001401C3490

inline D2UnitStrc* GetLeftHand_1401C36C0(D2InventoryStrc* pInventory)
{
    D2UnitStrc* pItem = nullptr;
    if (pInventory)
        pItem = INVENTORY_GetLeftHandWeapon(pInventory);
    return pItem;
}

// 0x00000001401C36C0
void sub_00000001401C36C0(void* pArg1, D2UnitStrc* pUnit, D2SkillStrc* pSkill, void* pArg4, int nLevel, int* pValue, int* pColor)
{
    D2UnitStrc* pItem = GetLeftHand_1401C36C0(sub_0000000140236970(pUnit));
    *pValue = 0;
    *pColor = 0;
    SKILLDESC_GetAttackRatingValues(pUnit, pValue, pColor, nLevel, pSkill, pItem);
}
