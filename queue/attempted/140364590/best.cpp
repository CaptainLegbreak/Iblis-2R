#include "D2Assert.h"

struct D2DrlgActStrc;

struct D2DrlgLevelStrc
{
    char _unk0x00[0x1F8];
    int eLevelId;                           // 0x1F8
};

struct D2DrlgRoomStrc
{
    char _unk0x00[0x90];
    D2DrlgLevelStrc* ptDrlgLevel;           // 0x90
};

struct D2ActiveRoomStrc
{
    char _unk0x00[0x18];
    D2DrlgRoomStrc* pDrlgRoom;              // 0x18
};

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
    char _unk0x107[0x190 - 0x107];
    D2DrlgActStrc** ppAct;                  // 0x190
};

struct D2DynamicPathStrc
{
    char _unk0x00[0x34];
    int dwPathPoints;                       // 0x34
    char _unk0x38[0x48 - 0x38];
    unsigned int dwFlags;                   // 0x48
};

struct D2StaticPathStrc
{
    char _unk0x00[0x21];
    bool bRoomNeedsUpdate;                  // 0x21
};

struct D2PathPointStrc
{
    unsigned short X;                       // 0x00
    unsigned short Y;                       // 0x02
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x0C - 0x04];
    int dwAnimMode;                         // 0x0C
    char _unk0x10[0x18 - 0x10];
    unsigned char nAct;                     // 0x18
    char _unk0x19[0x20 - 0x19];
    D2DrlgActStrc* pDrlgAct;                // 0x20
    char _unk0x28[0x38 - 0x28];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char _unk0x40[0x128 - 0x40];
    unsigned int dwFlagEx2;                 // 0x128
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned char DATATBLS_GetActFromLevel(unsigned char nVersion, int nLevelId);   // 0x00000001402593D0
int sub_000000014028D740(D2DynamicPathStrc* pPath, D2ActiveRoomStrc* pDestRoom, D2PathPointStrc tDest);   // 0x000000014028D740
void sub_0000000140375C40(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom);   // 0x0000000140375C40
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
void sub_00000001403AAEE0(D2GameStrc* pGame, D2UnitStrc* pUnit, bool bArg);   // 0x00000001403AAEE0
void sub_000000014026CC80(D2DynamicPathStrc* pPath, int nCollisionMask);   // 0x000000014026CC80

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline int DRLGROOM_GetLevelId(D2DrlgRoomStrc* pDrlgRoom)
{
    return pDrlgRoom->ptDrlgLevel->eLevelId;
}

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
    {
        return 0;
    }

    return DRLGROOM_GetLevelId(pRoom->pDrlgRoom);
}

inline unsigned char UNITS_GetAct(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->nAct;
}

inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline int MONSTERS_IsDead(D2UnitStrc* pMonster)
{
    const int nUnitType = pMonster ? pMonster->dwUnitType : 6;
    if (nUnitType != 1)
    {
        return 0;
    }

    return pMonster->dwAnimMode == 0 || pMonster->dwAnimMode == 12;
}

inline int PATH_PlaceUnitAtDestination(D2DynamicPathStrc* pDynamicPath, D2ActiveRoomStrc* pDestRoom, unsigned int nDestX, unsigned int nDestY)
{
    D2PathPointStrc tCoords;
    tCoords.X = static_cast<unsigned short>(nDestX);
    tCoords.Y = static_cast<unsigned short>(nDestY);
    const int bResult = sub_000000014028D740(pDynamicPath, pDestRoom, tCoords);
    if (!bResult)
    {
        return bResult;
    }

    pDynamicPath->dwPathPoints = 0;
    return 1;
}

inline void PATH_SetCurrentRoomInvalid(D2DynamicPathStrc* pDynamicPath, int bInvalid)
{
    if (bInvalid)
    {
        pDynamicPath->dwFlags |= 2;
    }
    else
    {
        pDynamicPath->dwFlags &= ~2;
    }
}

inline void UNITS_SetCurrentRoomInvalid(D2UnitStrc* pUnit, int bInvalid)
{
    D2_ASSERT(pUnit);

    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        pUnit->pStaticPath->bRoomNeedsUpdate = bInvalid != 0;
        return;

    default:
        PATH_SetCurrentRoomInvalid(UNITS_GetDynamicPath(pUnit), bInvalid);
        return;
    }
}

// Moves a pet to a point in a room: out of its old room, into the new one's act, and with its collision set again.
// After Iblis-Codex's PLAYERPETS_RelocatePet.
// 0x0000000140364590
void PLAYERPETS_RelocatePet(D2GameStrc* pGame, D2UnitStrc* pPet, D2ActiveRoomStrc* pUnused, D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    D2ActiveRoomStrc* pPetRoom = UNITS_GetRoom(pPet);
    if (pRoom)
    {
        if (UNITS_GetAct(pPet) != DATATBLS_GetActFromLevel(pGame->nDataSet, DUNGEON_GetLevelIdFromRoom(pRoom)))
        {
            PATH_PlaceUnitAtDestination(UNITS_GetDynamicPath(pPet), nullptr, 0, 0);
        }
    }

    PATH_PlaceUnitAtDestination(UNITS_GetDynamicPath(pPet), pRoom, nX, nY);

    if (pRoom != pPetRoom)
    {
        UNITS_SetCurrentRoomInvalid(pPet, 1);
        sub_0000000140375C40(pGame, pPet, pPetRoom);
    }

    const unsigned char nAct = DATATBLS_GetActFromLevel(pGame->nDataSet, DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pPet)));
    pPet->pDrlgAct = pGame->ppAct[nAct];
    pPet->nAct = nAct;
    sub_00000001402AA2B0(pPet);

    pPet->dwFlagEx2 |= 0x10000;
    sub_00000001402AA2B0(pPet);

    sub_00000001403AAEE0(pGame, pPet, true);
    if (!MONSTERS_IsDead(pPet))
    {
        if (D2DynamicPathStrc* pPath = UNITS_GetDynamicPath(pPet))
        {
            sub_000000014026CC80(pPath, 0x100);
        }
    }
}
