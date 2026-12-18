// Supported complete unpaired14058A960 + Codex ItemsMagic ApplyLegacyLowQuality.
// Identity: full durability1/3 and75% damage/armor flow plus exact known ordinary callee set.
#include "D2Assert.h"
struct Context_140250EA0;struct Item_140250EA0;struct Record_1400F94C0;
struct D2SeedStrc {unsigned low,high;};
struct ItemData {unsigned quality;D2SeedStrc seed;};
struct D2UnitStrc {int type,classId;char gap8[8];ItemData*data;char gap18[0x10];D2SeedStrc seed;char gap30[0x58];Context_140250EA0*stats;char gap90[0x12d];unsigned char version;};
struct D2ItemsTxt {char gap[0x121];unsigned char nDurability;char tail[0x1c0-0x122];};
struct D2LowQualityItemsTxt;
struct D2LowQualityItemsTable {D2LowQualityItemsTxt*rows;unsigned long long nCount;};
struct Tables {char gap[0x16a8];D2LowQualityItemsTable lowQuality;};struct TableSlot {Tables*tables;void*unused;};
extern TableSlot g_0000000141E14C40[4]; // 0x141E14C40
inline unsigned char UNITS_GetDataSet(const D2UnitStrc*u){if(!u)return 0;return u->version;}
inline const D2LowQualityItemsTable* DATATBLS_GetLowQualityItemsTable(unsigned char version){D2_ASSERT(version>=1&&version<=3);return &g_0000000141E14C40[version].tables->lowQuality;}
D2ItemsTxt* sub_000000014025BCE0(unsigned char,int); // 0x14025BCE0
void sub_0000000140273BC0(D2UnitStrc*,int); // 0x140273BC0
int sub_0000000140272840(D2UnitStrc*); // 0x140272840
int sub_0000000140273980(D2UnitStrc*,int); // 0x140273980
int sub_000000014026FA00(D2UnitStrc*); // 0x14026FA00
void sub_0000000140254410(D2UnitStrc*,int,int,unsigned short); // 0x140254410
int sub_0000000140254600(D2UnitStrc*,int,unsigned short); // 0x140254600
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int sub_0000000140250EA0(Context_140250EA0*,int,Item_140250EA0*); // 0x140250EA0
inline int STATLIST_GetUnitBaseStat(D2UnitStrc*u,int stat,unsigned short layer){if(!u)return 0;auto record=sub_00000001400F94C0(u->version,stat);if(!record)return 0;if(!u->stats)return 0;return sub_0000000140250EA0(u->stats,(stat<<16)+layer,reinterpret_cast<Item_140250EA0*>(record));}
inline D2SeedStrc* ITEMS_GetItemSeed(D2UnitStrc*u){if(u&&u->type==4){if(auto data=u->data)return &data->seed;}return nullptr;}
inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc*u){D2_ASSERT(u);return &u->seed;}
inline unsigned Roll(D2SeedStrc*s){unsigned long long n=0x6ac690c5ull*s->low+s->high;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return(unsigned)n;}
__forceinline unsigned SEED_RollLimitedRandomNumber(D2SeedStrc*s,int maximum){if(maximum<=0)return 0;if((maximum-1)&maximum)return Roll(s)%(unsigned)maximum;return Roll(s)&(maximum-1);}
struct D2ItemDropStrc;
// Count narrowing is the observed retail low DWORD; old source's detailed NarrowCast assertion is absent here.
// 0x1403CDAD0
int sub_00000001403CDAD0(D2UnitStrc* pItem, D2ItemDropStrc* pItemDrop)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pItem);
    const D2LowQualityItemsTable* pLowQualityItemsTable = DATATBLS_GetLowQualityItemsTable(nDataSet);
    const D2ItemsTxt* pItemsTxtRecord = sub_000000014025BCE0(nDataSet, pItem->classId);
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
    sub_0000000140273BC0(pItem, SEED_RollLimitedRandomNumber(pSeed, nCount));

    int nResult = 0;
    if (sub_0000000140272840(pItem))
    {
        if (const D2ItemsTxt* pTxt = sub_000000014025BCE0(nDataSet, pItem->classId))
        {
            unsigned int nMaxDurability = pTxt->nDurability / 3;
            if (!nMaxDurability)
            {
                nMaxDurability = 1;
            }

            const unsigned int nHalf = nMaxDurability / 2;
            unsigned int nDurability = SEED_RollLimitedRandomNumber(UNITS_GetSeed(pItem), nHalf) + nHalf;
            if (!nDurability)
            {
                nDurability = 1;
            }

            sub_0000000140254410(pItem, 72, nDurability, 0);
            sub_0000000140254410(pItem, 73, nMaxDurability, 0);
        }
    }

    if (sub_0000000140273980(pItem, 0x2D))
    {
        int nMaxDamage = 75 * STATLIST_GetUnitBaseStat(pItem, 22, 0) / 100;
        if (nMaxDamage < 2)
        {
            nMaxDamage = 2;
        }
        sub_0000000140254410(pItem, 22, nMaxDamage, 0);

        int nMinDamage = 75 * STATLIST_GetUnitBaseStat(pItem, 21, 0) / 100;
        if (nMinDamage < 1)
        {
            nMinDamage = 1;
        }
        sub_0000000140254410(pItem, 21, nMinDamage, 0);

        int nMaxSecondaryDamage = 75 * STATLIST_GetUnitBaseStat(pItem, 24, 0) / 100;
        if (nMaxSecondaryDamage < 2)
        {
            nMaxSecondaryDamage = 2;
        }
        sub_0000000140254410(pItem, 24, nMaxSecondaryDamage, 0);

        int nMinSecondaryDamage = 75 * STATLIST_GetUnitBaseStat(pItem, 23, 0) / 100;
        if (nMinSecondaryDamage < 1)
        {
            nMinSecondaryDamage = 1;
        }
        sub_0000000140254410(pItem, 23, nMinSecondaryDamage, 0);

        if (sub_000000014026FA00(pItem))
        {
            int nMinThrowDamage = 75 * sub_0000000140254600(pItem, 159, 0) / 100;
            if (nMinThrowDamage < 2)
            {
                nMinThrowDamage = 2;
            }
            sub_0000000140254410(pItem, 159, nMinThrowDamage, 0);

            int nMaxThrowDamage = 75 * sub_0000000140254600(pItem, 160, 0) / 100;
            if (nMaxThrowDamage < 1)
            {
                nMaxThrowDamage = 1;
            }
            sub_0000000140254410(pItem, 160, nMaxThrowDamage, 0);
        }
        nResult = 1;
    }
    else if (sub_0000000140273980(pItem, 0x32))
    {
        int nArmorClass = 75 * STATLIST_GetUnitBaseStat(pItem, 31, 0) / 100;
        if (nArmorClass <= 0)
        {
            nArmorClass = 1;
        }
        sub_0000000140254410(pItem, 31, nArmorClass, 0);
        nResult = 1;
    }

    return nResult;
}
