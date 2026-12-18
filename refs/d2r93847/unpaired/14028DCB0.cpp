// Based on Iblis-Codex's SKILLDESC_GetWeaponDamage (1.14d 0x004E86F0, Source/D2Client/UI/SkillDesc.cpp): adds a
// skill's weapon damage (scaled by srcdam, the damage bonuses, strength/dexterity bonuses and the weapon's normal
// damage) to the skill description's min/max damage and picks the colour. D2R passes the unit first, reads the
// stats through the data-set aware getters and returns nothing.
struct D2UnitStrc;
struct D2SkillStrc;
struct D2InventoryStrc;
struct D2ItemsTxt;

struct D2SkillsTxt
{
    char _unk0x000[0x24];
    unsigned char nFlags24;                          // +0x24
    char _unk0x025[0x24D - 0x25];
    unsigned char nHitClass;                         // +0x24D
};

extern const unsigned int gdwBitMasks[32]; // 0x0000000141D996D0

int sub_000000014028F460();   // 0x000000014028F460
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int sub_00000001402F5170(D2UnitStrc* pUnit, D2UnitStrc* pItem, int nStatId);   // 0x00000001402F5170
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5C60
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
int STATES_CheckStateMaskDamBlueOnUnit(D2UnitStrc* pUnit);   // 0x0000000140336030
int STATES_CheckStateMaskDamRedOnUnit(D2UnitStrc* pUnit);   // 0x0000000140336060
const D2SkillsTxt* SKILLS_GetSkillsTxtFromSkill(const D2SkillStrc* pSkill);   // 0x000000014033CBC0
int SKILLS_GetWeaponMasteryBonus(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2SkillStrc* pSkill, int nType);   // 0x000000014033D4F0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
unsigned short sub_0000000140373490_GetItemsTxtValue(D2UnitStrc* pItem);   // 0x0000000140373490
unsigned short sub_00000001403736E0_GetItemsTxtValue(D2UnitStrc* pItem);   // 0x00000001403736E0
D2UnitStrc* INVENTORY_GetLeftHandWeapon(D2InventoryStrc* pInventory);   // 0x0000000140387690
int sub_0000000140388910(D2UnitStrc* pUnit, D2InventoryStrc* pInventory, int nArg);   // 0x0000000140388910

// 0x000000014028DCB0
void SKILLDESC_GetWeaponDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nBonus, int nAdd, D2SkillStrc* pSkill, int nSrcDam, D2UnitStrc* pItem, bool bStatBonus)
{
    if (!pSkill)
        return;

    const D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtFromSkill(pSkill);
    if (!pSkillsTxt)
        return;

#line 935 "D2Client\\src\\UI\\SkillDesc.cpp"
    D2InventoryStrc* pInventory = UNITS_GetInventory(pUnit, __FILE__, __LINE__);
    if (!pInventory)
        return;

    if (!pItem)
        pItem = INVENTORY_GetLeftHandWeapon(pInventory);

    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    int nMin;
    int nMax;
    if (pItem)
    {
#line 950 "D2Client\\src\\UI\\SkillDesc.cpp"
        DATATBLS_GetItemsTxtRecord(nDataSet, UNITS_GetUnitClassId(pItem, __FILE__, __LINE__));
        if (bStatBonus)
        {
            nMin = sub_00000001402F5170(pUnit, pItem, 0x15);
            nMax = sub_00000001402F5170(pUnit, pItem, 0x16);
        }
        else if (sub_0000000140388910(pUnit, pInventory, 0) != 2)
        {
            nMin = STATLIST_UnitGetStatValue(pUnit, 21, 0);
            nMax = STATLIST_UnitGetStatValue(pUnit, 22, 0);
        }
        else
        {
            nMin = STATLIST_UnitGetStatValue(pUnit, 23, 0);
            nMax = STATLIST_UnitGetStatValue(pUnit, 24, 0);
        }
    }
    else
    {
        nMin = STATLIST_UnitGetStatValue(pUnit, 21, 0) + 1;
        nMax = STATLIST_UnitGetStatValue(pUnit, 22, 0) + 2;
    }

    nMin += STATLIST_UnitGetStatValue(pUnit, 185, 0);
    nMax += STATLIST_UnitGetStatValue(pUnit, 186, 0);

    if (!nSrcDam)
        nSrcDam = pSkillsTxt->nHitClass;

    if (nSrcDam != 128)
    {
        nMin = nMin * nSrcDam / 128;
        nMax = nMax * nSrcDam / 128;
    }

    if (nSrcDam)
    {
        if (nMin < 1)
            nMin = 1;
        *pMinDamage += nMin;
        if (nMax < 2)
            nMax = 2;
        *pMaxDamage += nMax;
    }

    nBonus += STATLIST_UnitGetStatValue(pUnit, 25, 0);
    nBonus += SKILLS_GetWeaponMasteryBonus(pUnit, pItem, pSkill, 1);
    const int nMinPercent = STATLIST_UnitGetStatValue(pUnit, 18, 0);
    const int nMaxPercent = STATLIST_UnitGetStatValue(pUnit, 17, 0);
    if (pSkillsTxt->nFlags24 & gdwBitMasks[3])
    {
        const int nProgressive = sub_000000014028F460();
        if (nProgressive)
        {
            nBonus += nProgressive;
            *pColor = 3;
        }
    }

    int nDamage = 0;
    if (pItem)
    {
        // the bonus columns are signed shorts (movsx); the getters' verified definitions return unsigned short
        int nFactor = static_cast<short>(sub_00000001403736E0_GetItemsTxtValue(pItem));
        if (nFactor)
            nBonus += STATLIST_UnitGetStatValue(pUnit, 0, 0) * nFactor / 100;
        nFactor = static_cast<short>(sub_0000000140373490_GetItemsTxtValue(pItem));
        if (nFactor)
            nBonus += STATLIST_UnitGetStatValue(pUnit, 2, 0) * nFactor / 100;
        nDamage = STATLIST_UnitGetItemStatOrSkillStatValue(pItem, 111, 0);
    }
    else
    {
        nBonus += STATLIST_UnitGetStatValue(pUnit, 0, 0);
    }

    if (STATES_CheckStateMaskDamBlueOnUnit(pUnit))
        *pColor = 3;
    if (STATES_CheckStateMaskDamRedOnUnit(pUnit))
        *pColor = 1;

    nBonus = nBonus > -90 ? nBonus : -90;

    *pMinDamage = (nMinPercent + nBonus + 100) * *pMinDamage / 100 + nDamage + nAdd;
    *pMaxDamage = (nMaxPercent + nBonus + 100) * *pMaxDamage / 100 + nDamage + nAdd;
}
