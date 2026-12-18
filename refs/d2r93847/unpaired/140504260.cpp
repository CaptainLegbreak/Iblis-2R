// 0x0000000140504260  Source/D2Game/Unit/SUnitInactive.cpp
// Adapted from Iblis-Codex's SUNITINACTIVE_CompressUnitIfNeeded (1.14d, Source/D2Game/Unit/SUnitInactive.cpp).

#include "D2Assert.h"

struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    int dwClassId;                                   // +0x04
    char _unk0x08[0x11C];
    unsigned int dwFlags0124;                        // +0x124
};

struct D2ObjectsTxt
{
    char _unk0x00[0x131];
    unsigned char nRestore;                          // +0x131
    unsigned char nRestoreVirgins;                   // +0x132
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void SUNITINACTIVE_CompressMonsterIfNeeded(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140504B70
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
int DRLG_GetSaveMonstersFromLevelId(unsigned char nDataSet, int nLevelId);   // 0x0000000140327830
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
unsigned char D2GAME_CheckIfSparklyChest(D2UnitStrc* pUnit);   // 0x00000001404903D0
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nArg);   // 0x000000014048B890
void SUNITINACTIVE_CompressInactiveUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001405045D0
void sub_000000014048FAA0_RemoveAndFreeUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FAA0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
void UNITS_SetFlag(D2UnitStrc* pUnit, unsigned int dwFlag, int bSet);   // 0x000000014034E140
void UNITROOM_UpdatePath(D2UnitStrc* pUnit);   // 0x000000014038EEB0

// 0x0000000140504260
void SUNITINACTIVE_CompressUnitIfNeeded(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    const int nUnitType = pUnit->dwUnitType;
    const int nClassId = pUnit->dwClassId;
    int bCompress = 0;

    if (nUnitType == 1)
    {
        SUNITINACTIVE_CompressMonsterIfNeeded(pGame, pUnit);
        return;
    }

    if (DRLG_GetSaveMonstersFromLevelId(pGame->nDataSet, DUNGEON_GetLevelIdFromRoom(pRoom)) || pUnit->dwFlags0124 & 0x02000000)
    {
        bCompress = 1;
    }

    switch (nUnitType)
    {
    case 2:
    {
        if (nClassId == 0x3B || nClassId == 0x3C)
        {
            goto special;
        }

        const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pGame->nDataSet, nClassId);
        if (!pObjectsTxtRecord->nRestore || D2GAME_CheckIfSparklyChest(pUnit) & 2)
        {
            bCompress = 0;
        }

        if (pObjectsTxtRecord->nRestoreVirgins && UNITS_GetUnitMode(pUnit))
        {
            bCompress = 0;
        }

        EVENT_DeleteEvent(pGame, pUnit, 1, 0);
    }
    check:
        if (!bCompress)
        {
            break;
        }

    case 4:
    case 5:
        SUNITINACTIVE_CompressInactiveUnit(pGame, pUnit);
        break;

    case 0:
        if (STATES_CheckState(pUnit, 7))
        {
        special:
            EVENT_DeleteEvent(pGame, pUnit, 1, 0);
            UNITS_SetFlag(pUnit, 0x100, 1);
            SUNITINACTIVE_CompressInactiveUnit(pGame, pUnit);
            UNITROOM_UpdatePath(pUnit);
            return;
        }
        goto check;
    }

    if (nUnitType != 4)
    {
        sub_000000014048FAA0_RemoveAndFreeUnit(pGame, pUnit);
    }
}
