#include "D2Assert.h"

struct D2UnitStrc;
struct D2MapAIStrc;
// A unit placed on the map by its preset, waiting for the room to come alive.
struct D2PresetUnitStrc
{
    int nMode;                              // 0x00
    int nIndex;                             // 0x04
    int nXpos;                              // 0x08
    int unk0x0C;
    D2PresetUnitStrc* pNext;                // 0x10
    D2MapAIStrc* pMapAI;                    // 0x18
    int nUnitType;                          // 0x20
    int nYpos;                              // 0x24
    int bSpawned;                           // 0x28

    D2PresetUnitStrc(int nMonster, int nX, int nY)
    {
        pMapAI = nullptr;
        nXpos = nX;
        nYpos = nY;
        nUnitType = 1;
        nMode = 1;
        bSpawned = 0;
        nIndex = nMonster;
    }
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
    D2PresetUnitStrc* pPresetUnits;         // 0x98
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
struct D2GameStrc
{
    char unk0x00000[0x12C];
    unsigned int dwInitSeed;                // 0x12C
    char unk0x00130[0x18E50];
    unsigned int dwUberSandsCounter;        // 0x18F80
};
void SUNIT_SpawnPresetUnit(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2PresetUnitStrc* pPresetUnit);   // 0x00000001403782C0

inline D2PresetUnitStrc* DRLGROOM_GetPresetUnits(D2DrlgRoomStrc* pDrlgRoom)
{
    if (pDrlgRoom->dwFlags & 0x40000)
        return pDrlgRoom->pPresetUnits;
    if (pDrlgRoom->dwFlags & 0x4000000)
        return nullptr;
    pDrlgRoom->dwFlags |= 0x4000000;
    return pDrlgRoom->pPresetUnits;
}
inline D2PresetUnitStrc* DUNGEON_GetPresetUnitsFromRoom(D2ActiveRoomStrc* pRoom)
{
    D2_ASSERT(pRoom);
    return DRLGROOM_GetPresetUnits(pRoom->data);
}
inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}

// Spawns a room's preset units: objects and items at once, then its monsters. In the Pandemonium event's levels one
// object's place is kept for the boss instead.
// 0x00000001403783B0
void SUNIT_SpawnPresetUnitsInRoom(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom)
{
    if (!pGame)
        return;

    D2PresetUnitStrc* pPresetUnits = DUNGEON_GetPresetUnitsFromRoom(pRoom);
    bool bFinale = false;
    int nX = 0;
    int nY = 0;
    bool bRun1 = false;
    bool bRun2 = false;
    bool bRun3 = false;
    const int nLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
    for (D2PresetUnitStrc* i = pPresetUnits; i; i = i->pNext)
    {
        if (i->nUnitType == 1 || (i->bSpawned & 1))
            continue;
        if (nLevelId == 136)
        {
            if (i->nUnitType != 2 || (i->nIndex != 268 && i->nIndex != 26 && i->nIndex != 269))
                SUNIT_SpawnPresetUnit(pGame, pRoom, i);
            if (i->nIndex == 26 && DUNGEON_GetLevelIdFromRoom(pRoom) == 136)
            {
                nX = i->nXpos;
                nY = i->nYpos;
                bFinale = true;
            }
        }
        else if (nLevelId == 133)
        {
            if (i->nUnitType == 2 && i->nIndex == 397)
            {
                nX = i->nXpos;
                nY = i->nYpos;
                bRun1 = true;
            }
            else
            {
                SUNIT_SpawnPresetUnit(pGame, pRoom, i);
            }
        }
        else if (nLevelId == 134)
        {
            if (i->nUnitType == 2)
            {
                if (i->nIndex == 402)
                    continue;
                ++pGame->dwUberSandsCounter;
                if (pGame->dwUberSandsCounter == pGame->dwInitSeed % 3 + 3)
                {
                    nX = i->nXpos;
                    nY = i->nYpos;
                    bRun2 = true;
                    continue;
                }
            }
            SUNIT_SpawnPresetUnit(pGame, pRoom, i);
        }
        else if (nLevelId == 135)
        {
            if (i->nUnitType == 2 && i->nIndex == 397)
            {
                nX = i->nXpos;
                nY = i->nYpos;
                bRun3 = true;
            }
            else
            {
                SUNIT_SpawnPresetUnit(pGame, pRoom, i);
            }
        }
        else
        {
            SUNIT_SpawnPresetUnit(pGame, pRoom, i);
        }
    }

    if (nLevelId != 136)
    {
        for (D2PresetUnitStrc* i = pPresetUnits; i; i = i->pNext)
        {
            if (i->nUnitType == 1 && !(i->bSpawned & 1))
                SUNIT_SpawnPresetUnit(pGame, pRoom, i);
        }
    }
    else
    {
        if (bFinale)
        {
            D2PresetUnitStrc tPreset(704, nX, nY);
            SUNIT_SpawnPresetUnit(pGame, pRoom, &tPreset);
            tPreset.nIndex = 709;
            SUNIT_SpawnPresetUnit(pGame, pRoom, &tPreset);
            tPreset.nIndex = 705;
            SUNIT_SpawnPresetUnit(pGame, pRoom, &tPreset);
        }
    }

    if (bRun3)
    {
        D2PresetUnitStrc tPreset(706, nX, nY);
        SUNIT_SpawnPresetUnit(pGame, pRoom, &tPreset);
    }
    if (bRun1)
    {
        D2PresetUnitStrc tPreset(707, nX, nY);
        SUNIT_SpawnPresetUnit(pGame, pRoom, &tPreset);
    }
    if (bRun2)
    {
        D2PresetUnitStrc tPreset(708, 0, 0);
        SUNIT_SpawnPresetUnit(pGame, pRoom, &tPreset);
    }
}
