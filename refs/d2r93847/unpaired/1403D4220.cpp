// 0x00000001403D4220  Source/D2Common/Items/ItemMods.cpp
// Adapted from Iblis-Codex's ITEMMODS_CanItemHaveMagicAffix (1.14d, Source/D2Common/Items/ItemMods.cpp).

#include "D2Assert.h"

struct D2UnitStrc;

struct D2PropertyStrc
{
    short nProperty;                                 // +0x00
    short nPropertyHigh;                             // +0x02
};

struct D2MagicAffixTxt
{
    char _unk0x00[0x24];
    D2PropertyStrc pProperties[1];                   // +0x24
    char _unk0x28[0x42];
    short wIType[7];                                 // +0x6A
    short wEType[5];                                 // +0x78
};

struct D2PropertiesTxt
{
    char _unk0x00[0x20];
    unsigned short wStat[7];                         // +0x20
};

unsigned short ITEMS_GetItemFormat(D2UnitStrc* pItem);   // 0x00000001403730D0
unsigned int ITEMS_CheckIfStackable(D2UnitStrc* pUnit);   // 0x0000000140374660
int ITEMS_IsThrowable(D2UnitStrc* pUnit);   // 0x0000000140374710
int ITEMS_CheckIfSocketable(D2UnitStrc* pItem);   // 0x0000000140373610
unsigned char ITEMS_GetMaxSockets(D2UnitStrc* pItem);   // 0x000000014036EAD0
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2PropertiesTxt* DATATBLS_GetPropertiesTxtRecord(unsigned char nDataFlag, int nProperty);   // 0x00000001403D3210
int ITEMS_CheckItemTypeId(D2UnitStrc* pUnit, int nTargetType);   // 0x0000000140373890

// 0x00000001403D4220
int ITEMMODS_CanItemHaveMagicAffix(D2UnitStrc* pItem, const D2MagicAffixTxt* pMagicAffixTxtRecord)
{
    if (ITEMS_GetItemFormat(pItem) < 100 && (ITEMS_CheckIfStackable(pItem) || ITEMS_IsThrowable(pItem)))
    {
        return 0;
    }

    if (!(ITEMS_CheckIfSocketable(pItem) && ITEMS_GetMaxSockets(pItem)))
    {
        const D2PropertyStrc* pProperty = &pMagicAffixTxtRecord->pProperties[0];
        if (pProperty && pProperty->nProperty >= 0)
        {
            if (pProperty->nPropertyHigh)
            {
                return 0;
            }

            const int nProperty = *(const int*)pProperty;
            const unsigned char nDataSet = UNITS_GetDataSet(pItem);
            const D2PropertiesTxt* pPropertiesTxtRecord = DATATBLS_GetPropertiesTxtRecord(nDataSet, nProperty);
            if (!pPropertiesTxtRecord || pPropertiesTxtRecord->wStat[0] == 194)
            {
                return 0;
            }
        }
    }

    for (int i = 0; i < 5; ++i)
    {
        if (pMagicAffixTxtRecord->wEType[i] <= 0)
        {
            break;
        }

        if (ITEMS_CheckItemTypeId(pItem, pMagicAffixTxtRecord->wEType[i]))
        {
            return 0;
        }
    }

    for (int i = 0; i < 7; ++i)
    {
        if (pMagicAffixTxtRecord->wIType[i] <= 0)
        {
            break;
        }

        if (ITEMS_CheckItemTypeId(pItem, pMagicAffixTxtRecord->wIType[i]))
        {
            return 1;
        }
    }

    return 0;
}
