// The urn drops its treasure and opens; with the record's chance the first walking monster of the area's list spawns as a unique pack.
// Then its trap springs. From Iblis-Codex OBJECTS_OperateFunction68_EvilUrn and 93847.
// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2DrlgRoomStrc;
struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};

struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};

struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;              // 0x18
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2MonRegDataStrc
{
    short nMonHcIdx;                        // 0x00
    char unk0x02[0x32];
};

struct D2MonsterRegionStrc
{
    char unk0x00[0x1C];
    unsigned char nMonCount;                // 0x1C
    char unk0x1D[0x3];
    D2MonRegDataStrc pMonData[13];          // 0x20

    D2MonRegDataStrc* begin() { return pMonData; }
    D2MonRegDataStrc* end() { return pMonData + nMonCount; }
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int frame;                         // 0x170
    char unk0x174[0x5C];
    D2MonsterRegionStrc* pMonsterRegions[1]; // 0x1D0
};

struct D2UnitStrc
{
    char unk0x00[0xC];
    unsigned int mode;                      // 0x0C
};

struct D2ObjectsTxt
{
    char unk0x00[0x98];
    unsigned int dwFrameCnt[8];             // 0x98
    char unk0xB8[0x8C];
    unsigned int dwParm7;                   // 0x144
};

struct D2MonStats2Txt
{
    char unk0x00[0xF0];
    unsigned char nModeFlags;               // 0xF0
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* hObject;                    // 0x08
    D2UnitStrc* hPlayer;                    // 0x10
    D2SeedStrc* pSeed;                      // 0x18
    int nObjectIdx;                         // 0x20
};

void* sub_00000001403EECE0(D2ObjOperateFnStrc* pOp, int nQuality);   // 0x00000001403EECE0
// iblis: differs the urn tests the dropped item the function leaves in rax
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014027F320
struct D2TxtRecord_000000014029C050;
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char nVersion, unsigned int nObjectId);   // 0x000000014029C050
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pfCallback, int nArg5, int nArg6, int nArg7);   // 0x0000000140336310
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
struct Linked_14006CB50;
Linked_14006CB50* sub_000000014006CB50(unsigned char nVersion, int nMonsterId);   // 0x000000014006CB50
void* sub_00000001403DB9C0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, void* pCoords, int nMonsterId, int nArg5, int nArg6, int nArg7, int nArg8, short nArg9);   // 0x00000001403DB9C0
struct D2UnitStrc_14027D9A0;
unsigned char sub_000000014027D9A0(D2UnitStrc_14027D9A0* pUnit);   // 0x000000014027D9A0
struct Context;
void sub_00000001403E7510(Context* pOp, unsigned char nTrap);   // 0x00000001403E7510

inline int UNITS_GetUnitMode(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->mode : 0;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long nSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}

inline int MONSTERS_TestModeFlag2(unsigned char nVersion, int nMonsterId)
{
    const D2MonStats2Txt* pRecord = reinterpret_cast<const D2MonStats2Txt*>(sub_000000014006CB50(nVersion, nMonsterId));
    if (!pRecord)
        return 0;
    return pRecord->nModeFlags & 4;
}

// 0x00000001403EB260
int OBJECTS_OperateFunction68_EvilUrn(D2ObjOperateFnStrc* pOp)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0)
    {
        return 0;
    }

    if (sub_00000001403EECE0(pOp, 0))
    {
        UNITS_ChangeAnimMode(pOp->hObject, 1);
        const D2ObjectsTxt* pObjectsTxtRecord = reinterpret_cast<const D2ObjectsTxt*>(sub_000000014029C050(pOp->pGame->nItemsTxtVersion, pOp->nObjectIdx));
        Event(pOp->pGame, pOp->hObject, 1, (pObjectsTxtRecord->dwFrameCnt[1] >> 8) + pOp->pGame->frame + 1, nullptr, 0, 0, 0);
        if (SEED_RollRandomNumber(pOp->pSeed) % 255 <= pObjectsTxtRecord->dwParm7)
        {
            const int nLevelId = DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pOp->hObject));
            D2MonsterRegionStrc* pMonsterRegion = pOp->pGame->pMonsterRegions[nLevelId];
            D2MonRegDataStrc* const pEnd = pMonsterRegion->pMonData + static_cast<int>(pMonsterRegion->nMonCount);
            for (D2MonRegDataStrc* pData = pMonsterRegion->pMonData; pData != pEnd; ++pData)
            {
                if (MONSTERS_TestModeFlag2(pOp->pGame->nItemsTxtVersion, pData->nMonHcIdx))
                {
                    const int nMonsterId = pData->nMonHcIdx;
                    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pOp->hObject);
                    sub_00000001403DB9C0(pOp->pGame, pRoom, nullptr, nMonsterId, 1, 0, 0, 0, 0);
                    break;
                }
            }
        }

        sub_00000001403E7510(reinterpret_cast<Context*>(pOp), sub_000000014027D9A0(reinterpret_cast<D2UnitStrc_14027D9A0*>(pOp->hObject)) & 0x7F);
    }

    return 1;
}
