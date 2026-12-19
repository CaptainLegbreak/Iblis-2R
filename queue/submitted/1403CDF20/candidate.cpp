// Supported complete unpaired14058A960 + Codex ItemsMagic ApplyLegacyLowQuality.
// Identity: full durability1/3 and75% damage/armor flow plus exact known ordinary callee set.
#include "D2Assert.h"
struct StatList;struct StatRecord;struct Record_1400F94C0;
struct D2SeedStrc {unsigned low,high;};
struct ItemData {unsigned quality;D2SeedStrc seed;};
struct Unit {int type,classId;char gap8[8];ItemData*data;char gap18[0x10];D2SeedStrc seed;char gap30[0x58];StatList*stats;char gap90[0x12d];unsigned char version;};
struct Record_14025BCE0 {char gap[0x121];unsigned char nDurability;char tail[0x1c0-0x122];};
struct D2LowQualityItemsTxt;
struct D2LowQualityItemsTable {D2LowQualityItemsTxt*rows;unsigned long long nCount;};
struct Tables {char gap[0x16a8];D2LowQualityItemsTable lowQuality;};struct D2DataTablesSlotStrc {Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x141E14C40
inline unsigned char UNITS_GetDataSet(const Unit*u){if(!u)return 0;return u->version;}
inline const D2LowQualityItemsTable* DATATBLS_GetLowQualityItemsTable(unsigned char version){D2_ASSERT(version>=1&&version<=3);return &g_aDataTables[version].tables->lowQuality;}
Record_14025BCE0* DATATBLS_GetItemsTxtRecord(unsigned char,unsigned int); // 0x14025BCE0
void ITEMS_SetItemRow(Unit*,int); // 0x140273BC0
int sub_0000000140373540(Unit*); // 0x140272840
int ITEMS_CheckItemTypeId(Unit*,int); // 0x140273980
// iblis: differs typed equivalent unit prefix from actual supported source; canonical callers erase this pointer to void*.
int ITEMS_IsThrowable(Unit*); // 0x14026FA00
void sub_00000001402F7940(Unit*,int,int,unsigned short); // 0x140254410
// iblis: differs actual submitted254410 definition uses ushort layer; other callers declare int, all actual layer arguments here0.
int STATLIST_UnitGetItemStatOrSkillStatValue(Unit*,int,unsigned short); // 0x140254600
Record_1400F94C0* GetStatRecord(unsigned char,int); // 0x1400F94C0
int BaseStat(StatList*,int,StatRecord*); // 0x140250EA0
inline int STATLIST_GetUnitBaseStat(Unit*u,int stat,unsigned short layer){if(!u)return 0;auto record=GetStatRecord(u->version,stat);if(!record)return 0;if(!u->stats)return 0;return BaseStat(u->stats,(stat<<16)+layer,reinterpret_cast<StatRecord*>(record));}
inline D2SeedStrc* ITEMS_GetItemSeed(Unit*u){if(u&&u->type==4){if(auto data=u->data)return &data->seed;}return nullptr;}
inline D2SeedStrc* UNITS_GetSeed(Unit*u){D2_ASSERT(u);return &u->seed;}
inline unsigned Roll(D2SeedStrc*s){unsigned long long n=0x6ac690c5ull*s->low+s->high;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return(unsigned)n;}
__forceinline unsigned SEED_RollLimitedRandomNumber(D2SeedStrc*s,int maximum){if(maximum<=0)return 0;if((maximum-1)&maximum)return Roll(s)%(unsigned)maximum;return Roll(s)&(maximum-1);}
struct D2ItemDropStrc;
// Actual source ItemMods/current2D? staff-mod routine; unchanged opaque known gameplay helper, typed prefix ABI.
void ITEMS_AssignStaffModsForFormat(Unit*,D2ItemDropStrc*); // 0x00000001403CAC70
// iblis: differs real current helper has Unit*/Context* equivalent pointer views; this supported ItemsMagic source names the same item/drop inputs, passed unchanged.
inline int ClassId(Unit* item){D2_ASSERT(item);return item->classId;}
// Complete primary supported unpaired14058A610 ITEMS_ApplyLowQuality +Codex ItemsMagic; current33percent durability and75percent damage/armor distinguish legacy1/3. Actual count view is retailDWORD, no old source-only NarrowCast check added.
// 0x00000001403CDF20
int sub_00000001403CDF20(Unit* pItem, D2ItemDropStrc* pItemDrop)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pItem);
    const D2LowQualityItemsTable* pLowQualityItemsTable = DATATBLS_GetLowQualityItemsTable(nDataSet);
    const Record_14025BCE0* pItemsTxtRecord = DATATBLS_GetItemsTxtRecord(nDataSet, ClassId(pItem));
    if (!pLowQualityItemsTable)
    {
        return 0;
    }

    if (!pItemsTxtRecord)
    {
        return 0;
    }

    const int nCount = static_cast<int>(pLowQualityItemsTable->nCount);
    D2SeedStrc* pSeed = ITEMS_GetItemSeed(pItem);
    ITEMS_SetItemRow(pItem, SEED_RollLimitedRandomNumber(pSeed, nCount));

    int nResult = 0;
    if (sub_0000000140373540(pItem))
    {
        if (const Record_14025BCE0* pTxt = DATATBLS_GetItemsTxtRecord(nDataSet, ClassId(pItem)))
        {
            int nMaxDurability = 33 * pTxt->nDurability / 100;
            if (nMaxDurability < 1)
            {
                nMaxDurability = 1;
            }

            const unsigned int nHalf = (unsigned int)nMaxDurability / 2;
            unsigned int nDurability = SEED_RollLimitedRandomNumber(UNITS_GetSeed(pItem), nHalf) + nHalf;
            if (!nDurability)
            {
                nDurability = 1;
            }

            sub_00000001402F7940(pItem, 72, nDurability, 0);
            sub_00000001402F7940(pItem, 73, nMaxDurability, 0);
        }
    }

    if (ITEMS_CheckItemTypeId(pItem, 0x2D))
    {
        int nMaxDamage = 75 * STATLIST_GetUnitBaseStat(pItem, 22, 0) / 100;
        if (nMaxDamage < 2)
        {
            nMaxDamage = 2;
        }
        sub_00000001402F7940(pItem, 22, nMaxDamage, 0);

        int nMinDamage = 75 * STATLIST_GetUnitBaseStat(pItem, 21, 0) / 100;
        if (nMinDamage < 1)
        {
            nMinDamage = 1;
        }
        sub_00000001402F7940(pItem, 21, nMinDamage, 0);

        int nMaxSecondaryDamage = 75 * STATLIST_GetUnitBaseStat(pItem, 24, 0) / 100;
        if (nMaxSecondaryDamage < 2)
        {
            nMaxSecondaryDamage = 2;
        }
        sub_00000001402F7940(pItem, 24, nMaxSecondaryDamage, 0);

        int nMinSecondaryDamage = 75 * STATLIST_GetUnitBaseStat(pItem, 23, 0) / 100;
        if (nMinSecondaryDamage < 1)
        {
            nMinSecondaryDamage = 1;
        }
        sub_00000001402F7940(pItem, 23, nMinSecondaryDamage, 0);

        if (ITEMS_IsThrowable(pItem))
        {
            int nMinThrowDamage = 75 * STATLIST_UnitGetItemStatOrSkillStatValue(pItem, 159, 0) / 100;
            if (nMinThrowDamage < 2)
            {
                nMinThrowDamage = 2;
            }
            sub_00000001402F7940(pItem, 159, nMinThrowDamage, 0);

            int nMaxThrowDamage = 75 * STATLIST_UnitGetItemStatOrSkillStatValue(pItem, 160, 0) / 100;
            if (nMaxThrowDamage < 1)
            {
                nMaxThrowDamage = 1;
            }
            sub_00000001402F7940(pItem, 160, nMaxThrowDamage, 0);
        }
        nResult = 1;
    }
    else if (ITEMS_CheckItemTypeId(pItem, 0x32))
    {
        int nArmorClass = 75 * STATLIST_GetUnitBaseStat(pItem, 31, 0) / 100;
        if (nArmorClass <= 0)
        {
            nArmorClass = 1;
        }
        sub_00000001402F7940(pItem, 31, nArmorClass, 0);
        nResult = 1;
    }

    ITEMS_AssignStaffModsForFormat(pItem, pItemDrop);
    return nResult;
}
