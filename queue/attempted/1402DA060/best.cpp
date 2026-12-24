#include "D2Assert.h"
#include <string.h>
struct D2StatListStrc; struct D2InventoryStrc; struct StatRecord; struct D2SkillStrc;
struct MissileData{char p[12];short skill,level;};
struct D2UnitStrc{int dwUnitType,dwClassId;char p08[8];MissileData*pMissileData;char p18[0x70];D2StatListStrc*stats;char p90[0x12D];unsigned char nDataSet;};
struct D2MissileDamageDataStrc{
int nFlags,nMinDamage,nMaxDamage,nFireMinDamage,nFireMaxDamage,nFireLength,nLightMinDamage,nLightMaxDamage,nMagicMinDamage,nMagicMaxDamage,nColdMinDamage,nColdMaxDamage,nColdLength,nPoisonMinDamage,nPoisonMaxDamage,nPoisonLength,nPoisonCount;
unsigned char stateValue;char reserved45[3];int sourceScale;
int nLifeDrainMinDamage,nLifeDrainMaxDamage,nManaDrainMinDamage,nManaDrainMaxDamage,nStaminaDrainMinDamage,nStaminaDrainMaxDamage,nStunLength,nBurningMin,nBurningMax,nBurnLength,nDemonDamagePercent,nUndeadDamagePercent,nDamageTargetAC,nDamagePercent;};
static_assert(sizeof(D2MissileDamageDataStrc)==0x84,"modern damage payload");
struct D2MissilesTxt{char p0[0x24];unsigned char nMissileFlags[4];char p28[0xE4];unsigned char nElemType;char p10D[0x48];unsigned char nSrcDamage,nSrcMissDmg,nHoly;char p158[0x5E];short nSkill;};
struct D2SkillsTxt{char p0[0x24D];unsigned char nSrcDam;char p24E[0x36];unsigned char nEType;};
struct ItemRecord{char p0[0x116];short strength,dexterity;char p11A[0x11];unsigned char twoHand;char p12C[2];short type;};
struct ItemTypeRecord{char p0[0x10];unsigned char throwable;};
struct MonsterRecord{char p0[0xC];int hireling;};
D2SkillsTxt* SCMD(unsigned char,int); // 0x000000014006CD90
D2MissilesTxt* MissileRecord(unsigned char,int); // 0x00000001400DD730
StatRecord* StatCost(unsigned char,int); // 0x00000001400F94C0
int Total(D2StatListStrc*,int,StatRecord*); // 0x0000000140250F10
ItemRecord* ItemRow(unsigned char,unsigned); // 0x000000014025BCE0
ItemTypeRecord* TypeRow(unsigned char,int); // 0x000000014026DAD0
int ITEMSIsA(D2UnitStrc*,int); // 0x0000000140273980
D2InventoryStrc* Inventory(D2UnitStrc*); // 0x000000014027D6D0
D2UnitStrc* PLAYER_GetWeaponForSkill(D2UnitStrc*); // 0x00000001402826C0
void Merge(D2UnitStrc*,D2UnitStrc*); // 0x0000000140283C20
int CanDual(D2UnitStrc*); // 0x0000000140284320
int Equip(D2InventoryStrc*,D2UnitStrc**,int*,int*); // 0x00000001402884A0
int Wield(D2UnitStrc*,D2InventoryStrc*,unsigned char); // 0x0000000140288A60
int SKILLS_GetMinPhysDamage(unsigned char,D2UnitStrc*,int,int,int); // 0x0000000140292F40
int SKILLS_GetMaxPhysDamage(unsigned char,D2UnitStrc*,int,int,int); // 0x0000000140293180
int Mastery(D2UnitStrc*,int); // 0x00000001402933C0
int SKILLS_GetMinElemDamage(unsigned char,D2UnitStrc*,int,int,int); // 0x0000000140293570
int SKILLS_GetMaxElemDamage(unsigned char,D2UnitStrc*,int,int,int); // 0x0000000140293800
int SKILLS_GetElementalLength(unsigned char,D2UnitStrc*,int,int); // 0x0000000140293A70
int SKILLS_GetWeaponMasteryBonus(D2UnitStrc*,D2UnitStrc*,D2SkillStrc*,int); // 0x00000001402945D0
MonsterRecord* MonsterRow(unsigned char,int,int); // 0x00000001402B5C00
bool MISSILE_CheckCritical(D2UnitStrc*,D2UnitStrc*); // 0x00000001402D78F0
void MISSILE_AddElements(D2MissileDamageDataStrc*,D2UnitStrc*,int); // 0x00000001402D8E80
void MISSILE_ScaleElements(D2MissileDamageDataStrc*,int); // 0x00000001402D9F00
int MISSILE_GetMinDamage(unsigned char,D2UnitStrc*,D2UnitStrc*,int,int); // 0x00000001402DB5D0
int MISSILE_GetMaxDamage(unsigned char,D2UnitStrc*,D2UnitStrc*,int,int); // 0x00000001402DB760
int MISSILE_GetMinElemDamage(unsigned char,D2UnitStrc*,D2UnitStrc*,int,int); // 0x00000001402DB8F0
int MISSILE_GetMaxElemDamage(unsigned char,D2UnitStrc*,D2UnitStrc*,int,int); // 0x00000001402DBA80
// Physical pointer views preserve the complete source inputs; canonical older helper names its ignored slots ints.
int MISSILE_GetElementalLength(unsigned char,D2UnitStrc*,D2UnitStrc*,int,int); // 0x00000001402DBC10
__forceinline int Ratio(int value,int multiplier,int divisor){if(!divisor)return 0;if(value>0x100000){if(divisor>(value>>4))return int((long long)multiplier*value/divisor);return int(unsigned(multiplier)*unsigned(value/divisor));}if(multiplier>0x10000){if(divisor>(multiplier>>4))return int((long long)multiplier*value/divisor);return int(unsigned(value)*unsigned(multiplier/divisor));}return int(unsigned(multiplier)*unsigned(value))/divisor;}
__forceinline int STATLIST_UnitGetStatValue(D2UnitStrc*u,int stat,unsigned short layer){auto list=u->stats;if(!list)return 0;auto record=StatCost(u->nDataSet,stat);if(!record)return 0;return Total(list,(stat<<16)|layer,record);}
__forceinline D2MissilesTxt* DATATBLS_GetMissilesTxtRecordInline(int id,D2UnitStrc*u){return MissileRecord(u->nDataSet,id);}
__forceinline D2SkillsTxt* SCMD_GetSkillsTxtRecord(int id,D2UnitStrc*u){return SCMD(u->nDataSet,id);}
__forceinline int MISSILE_GetSkill(D2UnitStrc*u){if(u&&u->dwUnitType==3&&u->pMissileData)return u->pMissileData->skill;return 0;}
__forceinline D2UnitStrc* UNITS_GetWeaponForSkill(D2UnitStrc*u,int){return PLAYER_GetWeaponForSkill(u);}
__forceinline D2UnitStrc* UNITS_GetEquippedWeaponFromMonster(D2UnitStrc*u){if(u->dwUnitType!=1)return nullptr;auto inv=Inventory(u);if(!inv)return nullptr;D2UnitStrc*out;int body,left;if(Equip(inv,&out,&body,&left))return out;return nullptr;}
__forceinline unsigned int ITEMS_CheckWeaponIfTwoHanded(D2UnitStrc*u){auto row=ItemRow(u->nDataSet,u->dwClassId);D2_ASSERT(row);return row->twoHand;}
__forceinline short ITEMS_GetStrengthBonus(D2UnitStrc*u){if(u&&u->dwUnitType==4){auto row=ItemRow(u->nDataSet,u->dwClassId);if(row){short n=row->strength;return n==1?100:n;}}return 100;}
__forceinline short ITEMS_GetDexBonus(D2UnitStrc*u){if(u&&u->dwUnitType==4){auto row=ItemRow(u->nDataSet,u->dwClassId);if(row){short n=row->dexterity;return n==1?100:n;}}return 100;}
__forceinline int ITEMS_CheckIfThrowable(D2UnitStrc*u){if(u&&u->dwUnitType==4){auto row=ItemRow(u->nDataSet,u->dwClassId);int id=row?row->type:-1;auto t=TypeRow(u->nDataSet,id);return t?t->throwable:0;}return 0;}
__forceinline int INVENTORY_GetWieldType(D2UnitStrc*u,D2InventoryStrc*i){return Wield(u,i,0);}
__forceinline int MONSTERS_GetHirelingTypeId(D2UnitStrc*u){auto r=MonsterRow(u->nDataSet,u->nDataSet!=1,u->dwClassId);return r?r->hireling:0;}
__forceinline void UNITS_MergeDualWieldWeaponStatLists(D2UnitStrc*u,int){if(CanDual(u))Merge(u,PLAYER_GetWeaponForSkill(u));}

// 0x00000001402DA060
void MISSILE_CalculateDamageData(D2MissileDamageDataStrc* pMissileDamageData, D2UnitStrc* pOwner, D2UnitStrc* pOrigin, D2UnitStrc* pMissile, int nLevel, bool suppliedCritical, bool critical)
{
    memset(pMissileDamageData, 0, sizeof(D2MissileDamageDataStrc));
    if (!pOwner) return;
    if (!pMissile) return;
    if (pMissile->dwUnitType != 3) return;
    int missileId = pMissile->dwClassId;
    const unsigned char version=pMissile->nDataSet;
    D2MissilesTxt* pMissilesTxtRecord = MissileRecord(version,missileId);
    if (!pMissilesTxtRecord) return;

    int sourceDamage, originDamage, element;
    int physicalMin, physicalMax, elementMin, elementMax, elementLength;
    if (pMissilesTxtRecord->nSkill <= 0 && !(pMissilesTxtRecord->nMissileFlags[1] & 128))
    {
        sourceDamage = pMissilesTxtRecord->nSrcDamage;
        originDamage = pMissilesTxtRecord->nSrcMissDmg;
        physicalMin = MISSILE_GetMinDamage(version, pMissile, pOwner, missileId, nLevel);
        physicalMax = MISSILE_GetMaxDamage(version, pMissile, pOwner, missileId, nLevel);
        element = pMissilesTxtRecord->nElemType;
        elementMin = MISSILE_GetMinElemDamage(version, pMissile, pOwner, missileId, nLevel);
        elementMax = MISSILE_GetMaxElemDamage(version, pMissile, pOwner, missileId, nLevel);
        elementLength = MISSILE_GetElementalLength(version, pMissile, pOwner, missileId, nLevel);
        if (pMissilesTxtRecord->nMissileFlags[1] & 1)
        {
            elementMin += Ratio(elementMin, Mastery(pOwner, element), 100);
            elementMax += Ratio(elementMax, Mastery(pOwner, element), 100);
        }
    }
    else
    {
        int skill = pMissilesTxtRecord->nSkill;
        if (pMissilesTxtRecord->nMissileFlags[1] & 128)
        {
            skill = MISSILE_GetSkill((D2UnitStrc*)pMissile);
            if (skill <= 0) skill = pMissilesTxtRecord->nSkill;
        }
        D2SkillsTxt* pSkillsTxtRecord = SCMD(version,skill);
        if (!pSkillsTxtRecord) return;
        originDamage = 0;
        sourceDamage = pSkillsTxtRecord->nSrcDam;
        if (pMissilesTxtRecord->nSrcDamage == 255) sourceDamage = 0;
        physicalMin = SKILLS_GetMinPhysDamage(version, pOwner, skill, nLevel, 0);
        physicalMax = SKILLS_GetMaxPhysDamage(version, pOwner, skill, nLevel, 0);
        element = pSkillsTxtRecord->nEType;
        elementMin = SKILLS_GetMinElemDamage(version, pOwner, skill, nLevel, 1);
        elementMax = SKILLS_GetMaxElemDamage(version, pOwner, skill, nLevel, 1);
        elementLength = SKILLS_GetElementalLength(version, pOwner, skill, nLevel);
    }
    if (pMissilesTxtRecord->nHoly & 1) pMissileDamageData->nFlags |= 0x100;
    if (pMissilesTxtRecord->nHoly & 2) pMissileDamageData->nFlags |= 0x200;
    if (pMissilesTxtRecord->nHoly & 4) pMissileDamageData->nFlags |= 0x400;

    int sourceMin = 0;
    int sourceMax = 0;
    int percent = 0;
    int itemBonus = 0, maximumPercent = 0;
    D2UnitStrc* item = 0;
    if (sourceDamage)
    {
        pMissileDamageData->nFlags |= 1;
        if (pOwner->dwUnitType == 0)
            item = UNITS_GetWeaponForSkill(pOwner, 1);
        else if (pOwner->dwUnitType == 1 && Inventory(pOwner))
            item = UNITS_GetEquippedWeaponFromMonster(pOwner);
        if ((suppliedCritical ? critical : MISSILE_CheckCritical(pOwner, item))) pMissileDamageData->nFlags |= 2;
        int bonus = 0;
        if (item && item->dwUnitType == 4)
        {
            if ((pMissilesTxtRecord->nMissileFlags[1] & 64) && ITEMS_CheckWeaponIfTwoHanded(item))
                sourceDamage /= 2;
            bonus = SKILLS_GetWeaponMasteryBonus(pOwner, item, nullptr, 1);
            int strengthFactor = ITEMS_GetStrengthBonus(item);
            if (strengthFactor)
                bonus += STATLIST_UnitGetStatValue(pOwner, 0, 0) * strengthFactor / 100;
            int dexterityFactor = ITEMS_GetDexBonus(item);
            if (dexterityFactor)
                bonus += STATLIST_UnitGetStatValue(pOwner, 2, 0) * dexterityFactor / 100;
            if (ITEMS_CheckIfThrowable(item))
            {
                sourceMin = STATLIST_UnitGetStatValue(pOwner, 159, 0) << 8;
                sourceMax = STATLIST_UnitGetStatValue(pOwner, 160, 0) << 8;
            }
            else if (Inventory(pOwner) && INVENTORY_GetWieldType(pOwner, Inventory(pOwner)) == 2)
            {
                sourceMin = STATLIST_UnitGetStatValue(pOwner, 23, 0) << 8;
                sourceMax = STATLIST_UnitGetStatValue(pOwner, 24, 0) << 8;
            }
            else
            {
                sourceMin = STATLIST_UnitGetStatValue(pOwner, 21, 0) << 8;
                sourceMax = STATLIST_UnitGetStatValue(pOwner, 22, 0) << 8;
            }
            if (ITEMSIsA(item, 57)) pMissileDamageData->nUndeadDamagePercent += 50;
        }
        else
        {
            if (pOwner->dwUnitType == 1 && MONSTERS_GetHirelingTypeId(pOwner))
                percent = STATLIST_UnitGetStatValue(pOwner, 2, 0);
            sourceMin = STATLIST_UnitGetStatValue(pOwner, 21, 0) << 8;
            sourceMax = STATLIST_UnitGetStatValue(pOwner, 22, 0) << 8;
        }
        sourceMin = sourceMin * sourceDamage / 128;
        sourceMax = sourceMax * sourceDamage / 128;
        percent += STATLIST_UnitGetStatValue(pOwner, 25, 0) + bonus;
        itemBonus = STATLIST_UnitGetStatValue(pOwner, 18, 0);
        maximumPercent = STATLIST_UnitGetStatValue(pOwner, 17, 0);
        const int nDemonBonus = STATLIST_UnitGetStatValue(pOwner, 121, 0);
        pMissileDamageData->nDemonDamagePercent += nDemonBonus;
        const int nUndeadBonus = STATLIST_UnitGetStatValue(pOwner, 122, 0);
        pMissileDamageData->nUndeadDamagePercent += nUndeadBonus;
        const int nArmorReduction = STATLIST_UnitGetStatValue(pOwner, 120, 0);
        pMissileDamageData->nDamageTargetAC += nArmorReduction;
        if (STATLIST_UnitGetStatValue(pOwner, 103, 0)) pMissileDamageData->nFlags |= 0x100;
        if (STATLIST_UnitGetStatValue(pOwner, 104, 0)) pMissileDamageData->nFlags |= 0x200;
        if (STATLIST_UnitGetStatValue(pOwner, 106, 0)) pMissileDamageData->nFlags |= 0x400;
    }
    else if (originDamage && pOrigin)
    {
        if ((suppliedCritical ? critical : MISSILE_CheckCritical(pOrigin, 0))) pMissileDamageData->nFlags |= 2;
        sourceMin = STATLIST_UnitGetStatValue(pOrigin, 21, 0) * originDamage / 128;
        sourceMax = STATLIST_UnitGetStatValue(pOrigin, 22, 0) * originDamage / 128;
        percent = STATLIST_UnitGetStatValue(pOrigin, 25, 0);
        itemBonus = STATLIST_UnitGetStatValue(pOrigin, 18, 0);
        maximumPercent = STATLIST_UnitGetStatValue(pOrigin, 17, 0);
        const int nDemonBonus = STATLIST_UnitGetStatValue(pOrigin, 121, 0);
        pMissileDamageData->nDemonDamagePercent += nDemonBonus;
        const int nUndeadBonus = STATLIST_UnitGetStatValue(pOrigin, 122, 0);
        pMissileDamageData->nUndeadDamagePercent += nUndeadBonus;
        const int nArmorReduction = STATLIST_UnitGetStatValue(pOrigin, 120, 0);
        pMissileDamageData->nDamageTargetAC += nArmorReduction;
    }
    percent += STATLIST_UnitGetStatValue(pMissile, 25, 0);
    if (itemBonus > maximumPercent) percent += itemBonus;
    else percent += maximumPercent;
    if (percent <= -90) percent = -90;
    pMissileDamageData->nDamagePercent = percent;
    pMissileDamageData->nMinDamage = sourceMin + physicalMin;
    pMissileDamageData->nMaxDamage = sourceMax + physicalMax;
    if (element)
    {
        switch (element)
        {
        case 1: pMissileDamageData->nFireMinDamage = elementMin; pMissileDamageData->nFireMaxDamage = elementMax; pMissileDamageData->nFireLength = elementLength; break;
        case 2: pMissileDamageData->nLightMinDamage = elementMin; pMissileDamageData->nLightMaxDamage = elementMax; break;
        case 3: pMissileDamageData->nMagicMinDamage = elementMin; pMissileDamageData->nMagicMaxDamage = elementMax; break;
        case 4: case 12: pMissileDamageData->nColdMinDamage = elementMin; pMissileDamageData->nColdMaxDamage = elementMax; pMissileDamageData->nColdLength = elementLength; break;
        case 5: pMissileDamageData->nPoisonMinDamage = elementMin; pMissileDamageData->nPoisonMaxDamage = elementMax; pMissileDamageData->nPoisonLength = elementLength; break;
        case 6: pMissileDamageData->nLifeDrainMinDamage = elementMin; pMissileDamageData->nLifeDrainMaxDamage = elementMax; break;
        case 7: pMissileDamageData->nManaDrainMinDamage = elementMin; pMissileDamageData->nManaDrainMaxDamage = elementMax; break;
        case 8: pMissileDamageData->nStaminaDrainMinDamage = elementMin; pMissileDamageData->nStaminaDrainMaxDamage = elementMax; break;
        case 9: pMissileDamageData->nStunLength = elementLength; break;
        case 11: pMissileDamageData->nBurningMin = elementMin; pMissileDamageData->nBurningMax = elementMax; pMissileDamageData->nBurnLength = elementLength; break;
        }
    }
    if (sourceDamage)
    {
        UNITS_MergeDualWieldWeaponStatLists(pOwner, 1);
        MISSILE_AddElements(pMissileDamageData, pOwner, 8);
        MISSILE_ScaleElements(pMissileDamageData, sourceDamage);
        
    }
    else if (originDamage && pOrigin)
    {
        MISSILE_AddElements(pMissileDamageData, pOrigin, 0);
        MISSILE_ScaleElements(pMissileDamageData, originDamage);
    }
}


