// iblis: std:c++17
#include "D2Assert.h"

struct D2StatListStrc
{
    char unk0x000[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x020[0xAF0 - 0x20];
    unsigned int aStates[8];                // 0xAF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int nClassId;                           // 0x004
    char unk0x008[0x88 - 0x08];
    D2StatListStrc* stats;                  // 0x088
    char unk0x090[0x1BD - 0x90];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStatesTxtRecordCount;              // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct D2GameStrc;
struct D2InventoryStrc;

// How a belt is laid out.
struct Record
{
    int n0;                                 // 0x000
    unsigned char nBoxes;                   // 0x004
    void* aRest[35];                        // 0x008
};
// An item's row in the items table.
struct Record_140214DE0
{
    char unk0x000[0x140];
    unsigned char nBelt;                    // 0x140
};
Record_140214DE0* DATATBLS_GetItemsTxtRecord(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
void sub_0000000140297AD0(unsigned char nVersion, int nBelt, void* pUnused, Record* pOut);   // 0x0000000140297AD0
int sub_0000000140242B60(D2UnitStrc* pUnit, D2UnitStrc* pLeft, D2UnitStrc* pRight, int nBodyLoc);   // 0x0000000140242B60
// iblis: differs the same objects under the type this unit uses

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}

__forceinline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState < 0 || nState >= DATATBLS_GetDataTables(UNITS_GetVersion(pUnit))->nStatesTxtRecordCount)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (pStatList && pStatList->dwFlags < 0)
        return (pStatList->aStates[(unsigned int)nState >> 5] & (1u << ((unsigned int)nState & 31))) != 0;
    return 0;
}

inline unsigned char ITEMS_GetBeltType(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem->dwUnitType == 4);
    Record_140214DE0* pItemsTxt = DATATBLS_GetItemsTxtRecord(pItem->nItemsTxtVersion, pItem->nClassId);
    D2_ASSERT(pItemsTxt);
    return pItemsTxt->nBelt;
}

template <class Iter>
inline bool HasItems(Iter pFirst, Iter pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (*pFirst)
            return true;
    }
    return false;
}

// What lies where in an inventory laid out on its own.
struct Storage
{
    D2UnitStrc* pUnit;                      // 0x0000
    char unk0x0008[0x7C - 8];
    unsigned char nBoxWidth;                // 0x007C
    unsigned char nBoxHeight;               // 0x007D
    char unk0x007E[0x1398 - 0x7E];
    D2UnitStrc* aBoxItems[16][16];          // 0x1398
    D2UnitStrc* aBodyLocs[10];              // 0x1B98
    D2UnitStrc* aBelt[16];                  // 0x1BE8
    D2UnitStrc* aSwapBodyLocs[2];           // 0x1C68
    D2UnitStrc* pCursor;                    // 0x1C78
    unsigned short nBeltBoxes;              // 0x1C80

    bool sub_00000001402D5820(const Storage* pOld, bool bSkipBox) const;
};

// Says whether the unit can hold what lies here: what is in both hands and in the belt must fit,
// and without its box (the cube) nothing may lie in the box or have changed there.
// 0x00000001402D5820
bool Storage::sub_00000001402D5820(const Storage* pOld, bool bSkipBox) const
{
    if (!sub_0000000140242B60(pUnit, aBodyLocs[4], aBodyLocs[3], 5))
        return false;
    if (!sub_0000000140242B60(pUnit, aSwapBodyLocs[1], aSwapBodyLocs[0], 12))
        return false;
    if (UNITS_GetUnitType(pUnit) != 0 || STATES_CheckState(pUnit, 7) || STATES_CheckState(pUnit, 0xBA))
        return true;

    Record tBelt;
    sub_0000000140297AD0(UNITS_GetVersion(pUnit), aBodyLocs[7] ? ITEMS_GetBeltType(aBodyLocs[7]) : 2, nullptr /* never read; the original value isn't known */, &tBelt);
    if (HasItems(aBelt + tBelt.nBoxes, aBelt + 16))
        return false;
    if (bSkipBox)
        return true;

    bool bChanged = false;
    bool bEmpty = true;
    for (unsigned int nY = 0; (!bChanged || bEmpty) && nY < nBoxWidth; ++nY)
    {
        for (unsigned int nX = 0; (!bChanged || bEmpty) && nX < nBoxHeight; ++nX)
        {
            if (aBoxItems[nY][nX] != pOld->aBoxItems[nY][nX])
                bChanged = true;
            if (aBoxItems[nY][nX])
                bEmpty = false;
        }
    }
    if (!nBeltBoxes)
    {
        if (!pOld->nBeltBoxes && bChanged)
            return false;
        if (!bEmpty && pOld->nBeltBoxes)
            return false;
    }
    return true;
}
