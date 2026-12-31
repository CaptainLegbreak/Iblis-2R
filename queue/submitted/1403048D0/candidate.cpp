#include "D2Assert.h"
#include <string.h>

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
};
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nItemsTxtVersion;         // 0x0106
};
struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
struct D2WaypointDataStrc;
struct Record14029FB60
{
    char unk0x000[0xD];
    unsigned char nAct;                     // 0x00D
    char unk0x00E[0xEC - 0xE];
    unsigned char nWaypointNo;              // 0x0EC
};
struct D2ActsTxt
{
    int nTownLevelId;                       // 0x00
    char unk0x04[0x8C - 4];
};
struct D2DataTablesStrc
{
    char unk0x000[0x100];
    D2ActsTxt* pActsTxt;                 // 0x0100
    int actCount;                           // 0x0108
    char unk0x10C[0x1468 - 0x10C];
    int nLevelsTxtRecordCount;              // 0x1468
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
// What each townsperson offers.
struct Row
{
    short id;                               // 0x00
    char unk0x02[0x6];
    unsigned char b08;                      // 0x08
    unsigned char b09;                      // 0x09
    unsigned char nMercAct;                 // 0x0A
    char unk0x0B;
    int nTravelLevelId;                     // 0x0C: the town they take a player to
    unsigned char nTravelQuest;             // 0x10: the quest that has to be done first, counted from 1
    char unk0x11[0xB];
};
extern Row g_00000001418FFAE0[43];   // 0x00000001418FFAE0
#pragma pack(push, 1)
struct D2GSPacketClt38
{
    unsigned char nHeader;                  // 0x00
    int nUnitGUID;                          // 0x01
    int nLevelId;                           // 0x05
};
#pragma pack(pop)

D2UnitStrc* sub_0000000140377F60(D2UnitStrc* pUnit, int nUnitId);   // 0x0000000140377F60
Record14029FB60* sub_0000000140257E10(unsigned char nSlot, int nId);   // 0x0000000140257E10
D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the same objects under the names this unit uses
void sub_0000000140302C80(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nLevelId, int nTile);   // 0x0000000140302C80
void QUESTS_ActChange(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pVendor, int nNewLevel, int nOldLevel);   // 0x000000014031F470
D2WaypointDataStrc* sub_00000001402EFE20(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402EFE20
// iblis: differs the same objects under the names this unit uses
void sub_0000000140299380(D2WaypointDataStrc* pData, unsigned short nField);   // 0x0000000140299380
// iblis: differs the same objects under the names this unit uses

static const unsigned int g_dwBitMasks[] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};
__forceinline int BITMANIP_GetBitState(const unsigned char* pBuffer, int nBit)
{
    pBuffer += nBit >> 3;
    return *pBuffer & g_dwBitMasks[nBit & 7];
}
__forceinline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    return BITMANIP_GetBitState(pQuestFlags->pBuffer, static_cast<long long>(16 * nQuest) + nState) != 0;
}
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
__forceinline int DUNGEON_GetTownLevelIdFromActNo(unsigned char nVersion, unsigned char nAct)
{
    return DATATBLS_GetDataTables(nVersion)->pActsTxt[nAct].nTownLevelId;
}
__forceinline bool WAYPOINTS_GetWaypointNo(unsigned char nVersion, int nLevelId, unsigned short* pField)
{
    *pField = 0xFF;
    if (nLevelId >= DATATBLS_GetDataTables(nVersion)->nLevelsTxtRecordCount || nLevelId <= 0)
        return false;
    Record14029FB60* pRecord = sub_0000000140257E10(nVersion, nLevelId);
    if (!pRecord)
        return false;
    *pField = pRecord->nWaypointNo;
    return *pField != 0xFF;
}
inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwClassId : -1;
}
__forceinline Row* SUNITNPC_GetTableEntry(int nNpc)
{
    Row* pEntry = nullptr;
    for (int i = 0; i < 43; ++i)
    {
        if (pEntry)
            break;
        if (g_00000001418FFAE0[i].id == nNpc)
            pEntry = &g_00000001418FFAE0[static_cast<unsigned int>(i)];
    }
    return pEntry;
}

__forceinline void WAYPOINTS_ActivateWaypoint(D2WaypointDataStrc* pData, unsigned short nField) { sub_0000000140299380(pData, nField); }
// A townsperson takes the player to another act's town, and opens that town's waypoint for them.
// 0x00000001403048D0
int sub_00000001403048D0(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pMessage, int nSize)
{
    D2_ASSERT(sizeof(D2GSPacketClt38) == nSize);
    D2GSPacketClt38 tCommand;
    memcpy(&tCommand, pMessage, nSize);
    D2UnitStrc* pVendor = sub_0000000140377F60(pPlayer, tCommand.nUnitGUID);
    if (!pVendor)
        return 1;
     
    Row* pEntry = SUNITNPC_GetTableEntry(UNITS_GetClassId(pVendor));
    if (!pEntry || !pEntry->nTravelLevelId)
        return 1;
    if (pEntry->nTravelLevelId != tCommand.nLevelId)
        return 1;
    Record14029FB60* pLevel = sub_0000000140257E10(pGame->nItemsTxtVersion, pEntry->nTravelLevelId);
    if (!pLevel || (pGame->nItemsTxtVersion == 1 && pLevel->nAct == 4))
        return 1;
    if (pEntry->nTravelQuest > 42)
        return 1;
    if (!pEntry->nTravelQuest || QUESTRECORD_GetQuestState(sub_00000001402C4E80(pGame, pPlayer), pEntry->nTravelQuest - 1, 0))
        sub_0000000140302C80(pGame, pPlayer, pEntry->nTravelLevelId, 0);
    if (pEntry->nTravelQuest && QUESTRECORD_GetQuestState(sub_00000001402C4E80(pGame, pPlayer), pEntry->nTravelQuest - 1, 0))
    {
        const int nOldLevel = DUNGEON_GetTownLevelIdFromActNo(pGame->nItemsTxtVersion, pEntry->nMercAct);
        const int nNewLevel = DUNGEON_GetTownLevelIdFromActNo(pGame->nItemsTxtVersion, pLevel->nAct);
        // The third argument is the townsperson; the link dropped it as unused, so its value here is not known.
        QUESTS_ActChange(pGame, pPlayer, nullptr, nNewLevel, nOldLevel);
        unsigned short nField;
        if (WAYPOINTS_GetWaypointNo(pGame->nItemsTxtVersion, DUNGEON_GetTownLevelIdFromActNo(pGame->nItemsTxtVersion, pLevel->nAct), &nField))
        {
            D2WaypointDataStrc* pData = sub_00000001402EFE20(pGame, pPlayer);
            sub_0000000140299380(pData, nField);
        }
    }
    return 0;
}
