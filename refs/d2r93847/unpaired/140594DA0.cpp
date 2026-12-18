// 0x0000000140594DA0  Source/D2Game/Objects/ObjMode.cpp
// Adapted from Iblis-Codex OBJMODE_CalculateShrineStatBonus (1.14d): turns a shrine's percentage into a flat value
// of the unit's stat (attack rating through the to-hit helper, minimum damage of the wielded weapon), except for
// the stats that take the value as it is. D2R passes the data set.
struct D2UnitStrc;
struct D2InventoryStrc;
struct D2SkillStrc;

D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
D2UnitStrc* INVENTORY_GetLeftHandWeapon(D2InventoryStrc* pInventory);   // 0x0000000140387690
D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, unsigned int nOwnerGUID);   // 0x000000014033DCD0
// iblis: differs the owner GUID is an unsigned constant here: the original loads 0xFFFFFFFF outright where an int -1 would be derived from the zero in edx
void sub_0000000140593910(unsigned char nDataSet, D2UnitStrc* pUnit, int* pToHit, int bLeftWeapon, D2SkillStrc* pSkill, D2UnitStrc* pWeapon);   // 0x0000000140593910
D2UnitStrc* sub_000000014034B000(D2UnitStrc* pUnit);   // 0x000000014034B000
bool sub_0000000140348780(D2UnitStrc* pUnit);   // 0x0000000140348780
int sub_0000000140388910(D2UnitStrc* pUnit, D2InventoryStrc* pInventory, int nArg);   // 0x0000000140388910
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020

// 0x0000000140594DA0
int OBJMODE_CalculateShrineStatBonus(unsigned char nDataSet, int nUnused, int nStatId, int nValue, D2UnitStrc* pUnit)
{
    D2UnitStrc* pWeapon = nullptr;
    if (pUnit)
    {
#line 2251 "D2Game\\src\\Objects\\ObjMode.cpp"
        D2InventoryStrc* pInventory = UNITS_GetInventory(pUnit, __FILE__, __LINE__);
        if (pInventory)
        {
            pWeapon = INVENTORY_GetLeftHandWeapon(pInventory);
        }
    }

    int nStatValue;
    switch (nStatId)
    {
    case 11:
    case 27:
    case 39:
    case 41:
    case 43:
    case 45:
    case 85:
    case 171:
        return nValue;
    case 19:
    {
        D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, 0, 0xFFFFFFFF);
        sub_0000000140593910(nDataSet, pUnit, &nStatValue, 1, pSkill, pWeapon);
        return nValue * nStatValue / 100;
    }
    case 21:
    {
        int bTwoHanded = 0;
        if (sub_000000014034B000(pUnit) || (!sub_0000000140348780(pUnit) && pWeapon))
        {
#line 2281 "D2Game\\src\\Objects\\ObjMode.cpp"
            bTwoHanded = sub_0000000140388910(pUnit, UNITS_GetInventory(pUnit, __FILE__, __LINE__), 0) == 2;
        }

        if (bTwoHanded)
        {
            nStatValue = STATLIST_UnitGetStatValue(pUnit, 23, 0);
        }
        else
        {
            nStatValue = STATLIST_UnitGetStatValue(pUnit, 21, 0);
        }

        return nValue * nStatValue / 100;
    }
    default:
        nStatValue = STATLIST_UnitGetStatValue(pUnit, nStatId, 0);
        break;
    }

    return nValue * nStatValue / 100;
}
