#include "D2Assert.h"

struct D2UnitStrc;
int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer); // 0x00000001402F48C0
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer); // 0x00000001402F7D10
void sub_000000014036D8F0(D2UnitStrc* pItem, int nFlag, int bSet); // 0x000000014036D8F0
int ITEMS_CheckItemTypeId(D2UnitStrc* pUnit, int nTargetType); // 0x0000000140373890

static __forceinline void ITEMMODS_ScaleEtherealBaseStat(D2UnitStrc* pItem, int nStatId, unsigned short nLayer)
{
    STATLIST_SetUnitStat(pItem, nStatId, STATLIST_GetUnitBaseStat(pItem, nStatId, nLayer) * 3 / 2, nLayer);
}

// 0x00000001403D3510
void ITEMMODS_ApplyEthereal(D2UnitStrc* pItem)
{
#line 1786 "D2Common\\src\\Items\\ItemMods.cpp"
    D2_ASSERT(pItem);

    sub_000000014036D8F0(pItem, 0x400000, 1);
    if (ITEMS_CheckItemTypeId(pItem, 0x2D))
    {
        ITEMMODS_ScaleEtherealBaseStat(pItem, 21, 0);
        ITEMMODS_ScaleEtherealBaseStat(pItem, 22, 0);
        ITEMMODS_ScaleEtherealBaseStat(pItem, 23, 0);
        ITEMMODS_ScaleEtherealBaseStat(pItem, 24, 0);
        ITEMMODS_ScaleEtherealBaseStat(pItem, 159, 0);
        ITEMMODS_ScaleEtherealBaseStat(pItem, 160, 0);
    }
    else
        ITEMMODS_ScaleEtherealBaseStat(pItem, 31, 0);
}
