#include "D2Assert.h"

struct D2ItemDataStrc
{
    char pad00[0x4E];
    unsigned short w4E;                         // 0x4E
};
struct D2UnitStrc
{
    int dwUnitType;                             // 0x00
    int dwClassId;                              // 0x04
    char pad08[8];
    D2ItemDataStrc* pItemData;                  // 0x10
};
struct Affix_1401FC170
{
    int n00;                                    // 0x00
    int nGroup;                                 // 0x04
    char pad08[0x18];
};
struct D2DataTablesStrc
{
    char pad[0x1670];
    Affix_1401FC170* pAffixes;                  // 0x1690
    unsigned long long nAffixes;                // 0x1698
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;              // 0x00
    void* pUnused;                              // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Record_140214DE0
{
    char pad00[0x94];
    int nGroup;                                 // 0x94
};
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
int IsA(void*, int);   // 0x000000014022CD00

struct Group_1401FC170
{
    int a[3];                                   // 0x00
};
extern Group_1401FC170 g_00000001418FEFD0[20];   // 0x00000001418FEFD0

inline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline Group_1401FC170* GetGroup(int nGroup)
{
    if (nGroup >= 0)
    {
        const unsigned long long nIndex = (unsigned long long)nGroup;
        if (nIndex < 20)
            return g_00000001418FEFD0 + nIndex;
    }
    return nullptr;
}
inline unsigned short GetItemWord4E(const D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
    {
        if (!pItem->pItemData)
            return 0;
        return pItem->pItemData->w4E;
    }
    return 0;
}
inline Affix_1401FC170* GetAffix(unsigned char nVersion, unsigned short nIndex)
{
    D2DataTablesStrc* pTables = GetTables(nVersion);
    if (nIndex < pTables->nAffixes)
        return &pTables->pAffixes[nIndex];
    return nullptr;
}

// The group row of an item: by its own record for the two item types that carry one, else by its base item.
// 0x00000001401FC170
Group_1401FC170* sub_00000001401FC170(unsigned char nVersion, D2UnitStrc* pItem)
{
    Group_1401FC170* pGroup = nullptr;
    if (IsA(pItem, 0x12) || IsA(pItem, 0x16))
    {
        Affix_1401FC170* pAffix = GetAffix(nVersion, GetItemWord4E(pItem));
        if (pAffix)
            pGroup = GetGroup(pAffix->nGroup);
    }
    if (!pGroup)
    {
        unsigned int nClassId = -1;
        if (pItem)
            nClassId = pItem->dwClassId;
        Record_140214DE0* pRecord = sub_0000000140214DE0(nVersion, nClassId);
        if (pRecord)
            pGroup = GetGroup(pRecord->nGroup);
    }
    return pGroup;
}
