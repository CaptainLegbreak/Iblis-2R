#include "D2Assert.h"

// ITEMMODS_AssignProperty (1.14d 0x0065FEC0 in Source/D2Common/ITEMS/ItemMods.cpp, body from Iblis-Codex), D2R form:
// the record getters take the item's data set, the dispatch takes it first, and unique and set properties of a kind
// that the item's state refuses are skipped.

struct D2ItemDataStrc
{
    char _unk0x00[0x18];
    int dwItemFlags;                        // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x10 - 0x04];
    D2ItemDataStrc* pItemData;              // 0x10
    char _unk0x18[0x1BD - 0x18];
    unsigned char nDataSet;                 // 0x1BD
};
struct D2PropertyStrc
{
    short nProperty;                        // 0x00
    short nKind;                            // 0x02
    char _unk0x04[0x10 - 0x04];
};
struct D2MagicAffixTxt
{
    char _unk0x00[0x24];
    D2PropertyStrc aProperties[3];          // 0x24
};
struct D2RuneMods
{
    char _unk0x00[0x0C];
    D2PropertyStrc aProperties[12];         // 0x0C
};
struct Record_14008A1A0
{
    char _unk0x00[0x98];
    D2PropertyStrc aProperties[12];         // 0x98
};
struct Record_14008A210
{
    char _unk0x00[0x95];
    unsigned char nAddFunc;                 // 0x95
    char _unk0x96[0x2];
    D2PropertyStrc aProperties[9];          // 0x98
    D2PropertyStrc aPartialBoni[10];        // 0x128
};
extern const int g_00000001416413E0[];   // 0x00000001416413E0
extern const int g_0000000141641400[];   // 0x0000000141641400

int ITEMS_GetFileIndex(D2UnitStrc* pItem);   // 0x000000014022CEE0
Record_14008A1A0* sub_000000014008A1A0(unsigned char nVersion, int nId);   // 0x000000014008A1A0
Record_14008A210* sub_000000014008A210(unsigned char nVersion, int nId);   // 0x000000014008A210
unsigned short sub_000000014022EFB0(D2UnitStrc* pItem);   // 0x000000014022EFB0
const D2PropertyStrc* sub_00000001402838E0(const void* pMods, int nMod, int nPropSet);   // 0x00000001402838E0
void sub_0000000140286440(unsigned char nVersion, int nMode, D2UnitStrc* pUnit, D2UnitStrc* pItem, const void* pArg5, int nArg6, int nArg7, void* pArg8, const D2PropertyStrc* pProperty, int nState, int nArg11, D2UnitStrc* pArg12);   // 0x0000000140286440
// iblis: differs the same object, seen through the types this unit names

inline unsigned char GetDataSet(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nDataSet;
}

inline bool ITEMMODS_IsPropertyRefused(D2UnitStrc* pItem, const D2PropertyStrc* pProperty)
{
    return pItem && pItem->dwUnitType == 4 && pItem->pItemData && pItem->pItemData->dwItemFlags < 0 && pProperty && pProperty->nKind == 1;
}

inline const D2PropertyStrc* ITEMMODS_GetModsProperty(int nType, const void* pMods, unsigned int nMod, int nPropSet)
{
    switch (nType)
    {
    case 0:
        D2_ASSERT(pMods);
        D2_ASSERT(nMod < 3);
        return &((const D2MagicAffixTxt*)pMods)->aProperties[nMod];
    case 1:
        D2_ASSERT(nMod < 12);
        return &((const D2RuneMods*)pMods)->aProperties[nMod];
    case 2:
    case 5:
        return sub_00000001402838E0(pMods, nMod, nPropSet);
    case 6:
    case 7:
        return (const D2PropertyStrc*)pMods;
    }
    return nullptr;
}

inline int SetItemFlag(const Record_14008A210* pRecord, int nIndex)
{
    if (!pRecord->nAddFunc)
        return 0x40;
    return g_00000001416413E0[nIndex];
}

inline int SetItemState(const Record_14008A210* pRecord, int nIndex)
{
    if (!pRecord->nAddFunc)
        return 0;
    return g_0000000141641400[nIndex];
}

// 0x00000001402866E0
void sub_00000001402866E0(int nType, D2UnitStrc* pTargetUnit, D2UnitStrc* pItem, const void* pMods, int nPropSet, int nApplyType)
{
    const unsigned char nDataSet = GetDataSet(pItem);
    int nProperties = 0;
    switch (nType)
    {
    case 1:
        nProperties = 2;
        break;

    case 0:
    case 2:
    case 5:
        nProperties = 3;
        break;

    case 3:
        if (ITEMS_GetFileIndex(pItem) >= 0)
        {
            Record_14008A1A0* pUniqueItemsTxtRecord = sub_000000014008A1A0(nDataSet, ITEMS_GetFileIndex(pItem));
            if (pUniqueItemsTxtRecord)
            {
                for (int i = 0; i < 12; ++i)
                {
                    if (!ITEMMODS_IsPropertyRefused(pItem, &pUniqueItemsTxtRecord->aProperties[i]))
                        sub_0000000140286440(nDataSet, 3, nullptr, pItem, nullptr, 0, 0, nullptr, &pUniqueItemsTxtRecord->aProperties[i], 0, 0x40, nullptr);
                }
                return;
            }
        }
        return;

    case 4:
    {
        Record_14008A210* pSetItemsTxtRecord = sub_000000014008A210(nDataSet, ITEMS_GetFileIndex(pItem));
        if (!pSetItemsTxtRecord)
            return;

        if (!sub_000000014022EFB0(pItem))
        {
            for (int i = 0; i < 2; ++i)
                sub_0000000140286440(nDataSet, 4, nullptr, pItem, nullptr, 0, 0, nullptr, &pSetItemsTxtRecord->aProperties[i], 0, 0x40, nullptr);
            return;
        }

        for (int i = 0; i < 9; ++i)
        {
            if (!ITEMMODS_IsPropertyRefused(pItem, &pSetItemsTxtRecord->aProperties[i]))
                sub_0000000140286440(nDataSet, 4, nullptr, pItem, nullptr, 0, 0, nullptr, &pSetItemsTxtRecord->aProperties[i], 0, 0x40, nullptr);
        }

        for (int i = 0; i < 10; ++i)
        {
            if (!ITEMMODS_IsPropertyRefused(pItem, &pSetItemsTxtRecord->aProperties[i]))
            {
                const int nIndex = i / 2;
                const int nFlag = SetItemFlag(pSetItemsTxtRecord, nIndex);
                const int nState = SetItemState(pSetItemsTxtRecord, nIndex);
                sub_0000000140286440(nDataSet, 4, nullptr, pItem, nullptr, 0, 0, nullptr, &pSetItemsTxtRecord->aPartialBoni[i], nState, nFlag, nullptr);
            }
        }
        return;
    }

    default:
        return;
    }

    for (int nMod = 0; nMod < nProperties; ++nMod)
    {
        const D2PropertyStrc* pProperty = ITEMMODS_GetModsProperty(nType, pMods, nMod, nPropSet);
        if (!pProperty || pProperty->nProperty < 0)
            break;

        sub_0000000140286440(nDataSet, nType, nullptr, pItem, pMods, nMod, nPropSet, nullptr, pProperty, 0, 0x40, pTargetUnit);
    }
}
