// 0x0000000140474D60  Source/D2Game/Items/ItemMode.cpp
// D2R item-mode check after the weapons change (after D2MOO's ITEMMODE skill refresh, MIT): with a throwing weapon
// that is not a javelin in either hand the left / right skill must suit it, else the default throw skill is assigned;
// a selected skill the unit can no longer use is replaced by its switch-set skill when that one can be used.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2InventoryStrc;
struct D2SkillStrc;

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
D2UnitStrc* INVENTORY_GetLeftHandWeapon(D2InventoryStrc* pInventory);   // 0x0000000140387690
D2UnitStrc* INVENTORY_GetItemFromBodyLoc(D2InventoryStrc* pInventory, int nBodyLoc);   // 0x00000001403886D0
int ITEMS_CheckItemTypeId(D2UnitStrc* pUnit, int nTargetType);   // 0x0000000140373890
D2SkillStrc* UNITS_GetLeftSkill(D2UnitStrc* hUnit);   // 0x000000014034A540
D2SkillStrc* UNITS_GetRightSkill(D2UnitStrc* hUnit);   // 0x000000014034B400
int sub_0000000140475FD0(D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x0000000140475FD0
void sub_000000014034D180(D2UnitStrc* pUnit);   // 0x000000014034D180
void sub_000000014034D220(D2UnitStrc* pUnit);   // 0x000000014034D220
struct D2UnitGUIDStrc
{
    int nValue;
};

void sub_0000000140438A70(D2UnitStrc* pUnit, int bLeft, int nSkillId, int nOwnerGUID);   // 0x0000000140438A70
void sub_0000000140438A70(D2UnitStrc* pUnit, int bLeft, int nSkillId, D2UnitGUIDStrc tOwnerGUID);   // 0x0000000140438A70
// iblis: differs the owner GUID is passed as a 4-byte value object here
bool sub_000000014033A660(D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x000000014033A660
void sub_000000014034CEC0(D2UnitStrc* pUnit, int* pSkillId, int* pOwnerGUID);   // 0x000000014034CEC0
void sub_000000014034CF60(D2UnitStrc* pUnit, int* pSkillId, int* pOwnerGUID);   // 0x000000014034CF60
D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID);   // 0x000000014033DCD0

static __forceinline void ITEMMODE_RestoreSwitchSkill(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bLeft)
{
#line 812 "D2Game\\src\\Items\\ItemMode.cpp"
    D2_ASSERT(pUnit);
#line 813 "D2Game\\src\\Items\\ItemMode.cpp"
    D2_ASSERT(pSkill);
    if (!pUnit || !pSkill)
    {
        return;
    }

    int nSkillId;
    int nOwnerGUID;
    if (bLeft)
    {
        sub_000000014034CEC0(pUnit, &nSkillId, &nOwnerGUID);
    }
    else
    {
        sub_000000014034CF60(pUnit, &nSkillId, &nOwnerGUID);
    }

    D2SkillStrc* pSwitchSkill = SKILLS_GetSkillById(pUnit, nSkillId, nOwnerGUID);
    if (pSwitchSkill && pSwitchSkill != pSkill && sub_000000014033A660(pUnit, pSwitchSkill))
    {
        sub_0000000140438A70(pUnit, bLeft, nSkillId, nOwnerGUID);
    }
}

// 0x0000000140474D60
void sub_0000000140474D60(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) != 0)
    {
        return;
    }

    D2InventoryStrc* pInventory = UNITS_GetInventory(pUnit, "D2Game\\src\\Items\\ItemMode.cpp", 781);
    if (!pInventory)
    {
        return;
    }

    D2UnitStrc* pMainWeapon = INVENTORY_GetLeftHandWeapon(pInventory);
    D2UnitStrc* pRightArm = INVENTORY_GetItemFromBodyLoc(pInventory, 4);
    D2UnitStrc* pLeftArm = INVENTORY_GetItemFromBodyLoc(pInventory, 5);
    D2UnitStrc* pOffWeapon = pMainWeapon == pRightArm ? pLeftArm : pRightArm;
    if (pOffWeapon && !ITEMS_CheckItemTypeId(pOffWeapon, 45))
    {
        pOffWeapon = nullptr;
    }

    if (!pMainWeapon)
    {
        return;
    }

    D2SkillStrc* pLeftSkill;
    if (ITEMS_CheckItemTypeId(pMainWeapon, 48) && !ITEMS_CheckItemTypeId(pMainWeapon, 46))
    {
        pLeftSkill = UNITS_GetLeftSkill(pUnit);
        if (!sub_0000000140475FD0(pUnit, pLeftSkill))
        {
            sub_000000014034D180(pUnit);
            sub_0000000140438A70(pUnit, 1, 2, D2UnitGUIDStrc{ -1 });
            pLeftSkill = UNITS_GetLeftSkill(pUnit);
        }
    }
    else
    {
        pLeftSkill = UNITS_GetLeftSkill(pUnit);
    }

    if (!sub_000000014033A660(pUnit, pLeftSkill))
    {
        ITEMMODE_RestoreSwitchSkill(pUnit, pLeftSkill, 1);
    }

    D2SkillStrc* pRightSkill;
    if (pOffWeapon && ITEMS_CheckItemTypeId(pOffWeapon, 48) && !ITEMS_CheckItemTypeId(pOffWeapon, 46))
    {
        pRightSkill = UNITS_GetRightSkill(pUnit);
        if (!sub_0000000140475FD0(pUnit, pRightSkill))
        {
            sub_000000014034D220(pUnit);
            sub_0000000140438A70(pUnit, 0, 4, D2UnitGUIDStrc{ -1 });
            pRightSkill = UNITS_GetRightSkill(pUnit);
        }
    }
    else
    {
        pRightSkill = UNITS_GetRightSkill(pUnit);
    }

    if (!sub_000000014033A660(pUnit, pRightSkill))
    {
        ITEMMODE_RestoreSwitchSkill(pUnit, pRightSkill, 0);
    }
}
