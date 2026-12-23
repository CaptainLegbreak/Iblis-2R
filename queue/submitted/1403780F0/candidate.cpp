#include <cstring>

struct D2GameStrc;

struct D2DrlgLevelStrc
{
    char _unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};

struct D2DrlgRoomStrc
{
    char _unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;           // 0x90
};

struct D2ActiveRoomStrc
{
    char _unk0x00[0x18];
    D2DrlgRoomStrc* data;              // 0x18
};

struct D2UnitStrc
{
    char _unk0x00[0x124];
    unsigned int dwFlags;                   // 0x124
};

struct D2ItemDropStrc
{
    char _unk0x00[0x18];
    int nItemLvl;                           // 0x18
    char _unk0x1C[0x40 - 0x1C];
    int nQuality;                           // 0x40
    char _unk0x44[0xC8 - 0x44];
};

typedef D2UnitStrc* (*PRESETSPAWNFN)(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nClassId, int nX, int nY, int nMode);

extern PRESETSPAWNFN const g_00000001416481D0[9];   // 0x00000001416481D0
void* sub_00000001403767C0(int nType, int nClassId, int nX, int nY, void* pGame, void* pRoom, short nAllocFlags, int nMode, int nArg9, void* pArg10);   // 0x00000001403767C0
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403757F0
// iblis: differs the same object, seen through the types this unit names
D2UnitStrc* sub_0000000140360920(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nClassId, int nX, int nY, int nMode, short nArg7);   // 0x0000000140360920
int sub_000000014032B680(D2GameStrc* pGame, D2UnitStrc** ppItem, void* pSource, int bApply);   // 0x000000014032B680

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline int DRLGROOM_GetLevelId(D2DrlgRoomStrc* pDrlgRoom)
{
    return pDrlgRoom->pLevel->nLevelId;
}

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
    {
        return 0;
    }

    return DRLGROOM_GetLevelId(pRoom->data);
}

inline D2UnitStrc* OBJECTS_SpawnPresetObject(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nClassId, int nX, int nY, int nMode)
{
    const PRESETSPAWNFN pfSpawn = g_00000001416481D0[nClassId - 574];
    return pfSpawn(pGame, pRoom, nClassId, nX, nY, nMode);
}

// Creates a unit that a level's preset places: a monster, an object with a spawner of its own, or any other unit.
// After Iblis-Codex's SUNIT_CreatePresetUnit.
// 0x00000001403780F0
D2UnitStrc* SUNIT_CreatePresetUnit(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nUnitType, int nClassId, int nX, int nY, int nMode, int nUnitFlags, short nMonsterArg)
{
    D2UnitStrc* pUnit;
    D2UnitStrc* pItem;

    switch (nUnitType)
    {
    case 2:
        if (nClassId >= 574 && nClassId < 574 + 9)
        {
            pUnit = OBJECTS_SpawnPresetObject(pGame, pRoom, nClassId, nX, nY, nMode);
            if (pUnit)
            {
                pUnit->dwFlags |= 0x3000000;
            }
            return pUnit;
        }
        if (nClassId == 573)
        {
            return nullptr;
        }

    default:
        pItem = static_cast<D2UnitStrc*>(sub_00000001403767C0(nUnitType, nClassId, nX, nY, pGame, pRoom, 1, nMode, 0, nullptr));
        pUnit = pItem;
        if (nUnitType == 4 && pUnit)
        {
            D2ItemDropStrc tItemDrop;
            memset(&tItemDrop, 0, sizeof(tItemDrop));
            tItemDrop.nQuality = 2;
            tItemDrop.nItemLvl = DUNGEON_GetLevelIdFromRoom(pRoom);
            if (!sub_000000014032B680(pGame, &pItem, &tItemDrop, 1))
            {
                Remove(pGame, pUnit);
                return nullptr;
            }
        }
        if (pUnit)
        {
            pUnit->dwFlags |= 0x3000000;
        }
        break;

    case 1:
        pUnit = sub_0000000140360920(pGame, pRoom, nClassId, nX, nY, nMode, nMonsterArg);
        if (pUnit)
        {
            pUnit->dwFlags |= 0x3000000;
        }
        break;
    }

    return pUnit;
}
