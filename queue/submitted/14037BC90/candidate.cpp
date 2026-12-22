// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2StatListExStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x20[0xB10];
    unsigned int aStateBits[8];             // 0xB30
};
struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x50];
    unsigned int dwFlags;                   // 0x50
    char unk0x54[0x3C];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;              // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    char unk0x10[0x78];
    D2StatListExStrc* stats;          // 0x088
    char unk0x90[0x38];
    unsigned char nInteractType;            // 0x0C8
    char unk0xC9[0x5B];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;                 // 0x128
    char unk0x12C[0x1C];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char tableIndex;                 // 0x1BD
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2DataTablesStrc
{
    char unk0x00[0x2D0];
    int nFlagCount;                      // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char tableIndex)
{
    D2_ASSERT(tableIndex >= 1 && tableIndex <= 3);
    return g_aDataTables[tableIndex].pDataTables;
}

struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[0x37];
    UnitEvent* next;                        // 0x38
};
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020

inline void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    if (pUnit)
    {
        UnitEvent* pNext;
        for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
        {
            pNext = pEvent->next;
            if (pEvent->type == nType)
                sub_0000000140335020(pGame, pEvent);
        }
    }
}

struct Record1402A06A0
{
    char unk0x00[0x94];
    int bSaveMonsters;                      // 0x94
};
struct D2TxtRecord_000000014029C050
{
    char unk0x00[0x131];
    unsigned char nRestore;                 // 0x131
    unsigned char nRestoreVirgins;          // 0x132
};
Record1402A06A0* sub_00000001402A06A0(unsigned char tableIndex, int nLevelId);   // 0x00000001402A06A0
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char tableIndex, unsigned int nClassId);   // 0x000000014029C050
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_000000014037C140(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014037C140
void sub_000000014037B5B0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014037B5B0
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403757F0
// iblis: differs the same object under the type this unit uses
void sub_00000001402AA350(D2UnitStrc* pUnit);   // 0x00000001402AA350

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (pUnit)
    {
        switch (pUnit->dwUnitType)
        {
        case 0:
        case 1:
        case 3:
            if (nState >= 0 && nState < DATATBLS_GetDataTables(pUnit->tableIndex)->nFlagCount)
            {
                D2StatListExStrc* stats = pUnit->stats;
                if (stats && stats->dwFlags < 0)
                    return (stats->aStateBits[nState / 32] & (1u << (nState % 32))) != 0;
            }
            break;
        }
    }
    return 0;
}

// Puts a unit away while nobody is near: monsters have their own way, the rest is kept or thrown out by its type.
// 0x000000014037BC90
void SUNITINACTIVE_CompressUnitIfNeeded(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    const int nUnitType = pUnit->dwUnitType;
    const int nClassId = pUnit->dwClassId;
    int bCompress = 0;
    if (nUnitType == 1)
    {
        sub_000000014037C140(pGame, pUnit);
        return;
    }
    if (sub_00000001402A06A0(pGame->nItemsTxtVersion, DUNGEON_GetLevelIdFromRoom(pRoom))->bSaveMonsters || pUnit->dwFlagEx & 0x2000000)
        bCompress = 1;

    switch (nUnitType)
    {
    case 2:
    {
        if (nClassId == 59 || nClassId == 60)
        {
            EVENT_DeleteEvent(pGame, pUnit, 1);
            goto special;
        }
        const D2TxtRecord_000000014029C050* pObjectsTxtRecord = sub_000000014029C050(pGame->nItemsTxtVersion, nClassId);
        if (!pObjectsTxtRecord->nRestore || pUnit->nInteractType & 2)
            bCompress = 0;
        if (pObjectsTxtRecord->nRestoreVirgins && pUnit->mode)
            bCompress = 0;
        EVENT_DeleteEvent(pGame, pUnit, 1);
    }
    check:
        if (!bCompress)
            break;

    case 4:
    case 5:
        sub_000000014037B5B0(pGame, pUnit);
        break;

    case 0:
        if (STATES_CheckState(pUnit, 7))
        {
            EVENT_DeleteEvent(pGame, pUnit, 1);
        special:
            pUnit->secondaryFlags |= 0x100;
            sub_000000014037B5B0(pGame, pUnit);
            sub_00000001402AA350(pUnit);
            return;
        }
        goto check;
    }

    if (nUnitType != 4)
        Remove(pGame, pUnit);
}
