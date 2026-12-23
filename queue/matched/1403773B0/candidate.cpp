#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActStrc;
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nItemsTxtVersion;         // 0x0106
    char unk0x0107[0x89];
    D2ActStrc** actII;                      // 0x0190
    char unk0x0198[0x3498];
    D2UnitStrc* pSpecialList;               // 0x3630
};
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
struct ClientSpan
{
    void** p;                               // 0x00
    unsigned long long n;                   // 0x08

    void** begin() const { return p; }
    void** end() const { return p + n; }
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
    char unk0x20[0x48];
    ClientSpan tClients;                    // 0x68
};
// The fixed path of an object, item or tile.
struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    int nTargetX;                           // 0x08
    int nTargetY;                           // 0x0C
    int nStaticX;                           // 0x10
    int nStaticY;                           // 0x14
    char unk0x18[0x8];
    unsigned char nUnitSize;                // 0x20
    unsigned char nFlags;                   // 0x21
};
struct D2DynamicPathStrc
{
    char unk0x00[0x48];
    unsigned int dwFlags;                   // 0x48
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    unsigned int mode;                      // 0x00C
    char unk0x10[0x8];
    unsigned char nAct;                     // 0x018
    char unk0x19[0x7];
    D2ActStrc* pDrlgAct;                    // 0x020
    char unk0x28[0x10];
    union
    {
        D2StaticPathStrc* pStaticPath;      // 0x038
        D2DynamicPathStrc* pDynamicPath;    // 0x038
    };
    char unk0x40[0x118];
    D2UnitStrc* pListNext;                  // 0x158
};
struct D2TxtRecord_000000014029C050
{
    char unk0x00[0xE0];
    unsigned char aHasCollision[8];         // 0xE0
};
struct Unit;
struct Game;
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x00000001402593D0
void sub_000000014026BB40(D2ActiveRoomStrc* pRoom, int nX, int nY, D2UnitStrc* pUnit, int nUnused);   // 0x000000014026BB40
void sub_000000014030E7E0(Game* game, Unit* unit, int nArg3, int nArg4);   // 0x000000014030E7E0
void sub_00000001403AAB10(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY);   // 0x00000001403AAB10
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_00000001403AAEE0(Game* pGame, Unit* pUnit, unsigned char bForce);   // 0x00000001403AAEE0
void sub_0000000140377CF0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140377CF0
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char, unsigned int);   // 0x000000014029C050
void sub_000000014027EAC0(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014027EAC0
void sub_00000001402AA0C0(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom);   // 0x00000001402AA0C0
D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);   // 0x0000000140377260
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}
inline bool SUNIT_RoomHasClients(D2UnitStrc* pUnit)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return 0;
    const ClientSpan& tClients = pRoom->tClients;
    void** ppEnd = tClients.end();
    for (void** ppClient = tClients.begin(); ppClient != ppEnd; ++ppClient)
        D2_ASSERT(*ppClient);
    return static_cast<bool>(pRoom->tClients.n);
}
inline void UNITS_InitializeStaticPath(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    D2StaticPathStrc* pPath = pUnit->pStaticPath;
    pPath->nTargetX = (nX - nY) << 4;
    pPath->nTargetY = (nX + nY) << 3;
    pPath->nUnitSize = 0;
    pPath->nStaticX = nX;
    pPath->nStaticY = nY;
    pPath->pRoom = pRoom;
}
inline void SUNIT_AddToUnitList(D2UnitStrc* pUnit, D2GameStrc* pGame)
{
    D2UnitStrc** ppList;
    if (pUnit->dwUnitType == 5)
        ppList = &pGame->pSpecialList;
    else
        ppList = sub_0000000140377260(pUnit->dwUnitType, pGame, pUnit->id);
    D2UnitStrc* pPrevious = nullptr;
    D2UnitStrc* pNext = *ppList;
    for (; pNext; pNext = pNext->pListNext)
    {
        if (pNext->id <= pUnit->id)
        {
            D2_ASSERT(pNext->id != pUnit->id);
            break;
        }
        pPrevious = pNext;
    }
    pUnit->pListNext = pNext;
    if (pPrevious)
        pPrevious->pListNext = pUnit;
    else
        *ppList = pUnit;
}
inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}
inline void UNITS_SetCurrentRoomInvalid(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        pUnit->pStaticPath->nFlags = 1;
        break;
    default:
        UNITS_GetDynamicPath(pUnit)->dwFlags |= 2;
        break;
    }
}

inline void UNITS_SetAct(D2UnitStrc* pUnit, unsigned char nAct, D2ActStrc* pAct)
{
    pUnit->nAct = nAct;
    pUnit->pDrlgAct = pAct;
}

// Puts a unit into the game at a place: its path, its room, and the game's list of units.
// 0x00000001403773B0
void SUNIT_Add(D2UnitStrc* pUnit, int nX, int nY, D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int bSkipRoomUpdate)
{
    D2_ASSERT(pGame);
    D2_ASSERT(pUnit);
    const unsigned char nAct = DATATBLS_GetActFromLevel(pGame->nItemsTxtVersion, DUNGEON_GetLevelIdFromRoom(pRoom));
    UNITS_SetAct(pUnit, nAct, pGame->actII[nAct]);
    switch (pUnit->dwUnitType)
    {
    case 0:
        sub_000000014026BB40(pRoom, nX, nY, pUnit, 0);
        sub_000000014030E7E0(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), nX, nY);
        break;
    case 1:
        sub_000000014026BB40(pRoom, nX, nY, pUnit, 0);
        sub_00000001403AAB10(pGame, pUnit, nX, nY);
        if (SUNIT_RoomHasClients(pUnit))
            sub_00000001403AAEE0(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), 0);
        else
            // nullptr: the callee never reads it, and what the original passes is not known.
            sub_0000000140377CF0(nullptr, pUnit);
        break;
    case 2:
    {
        D2TxtRecord_000000014029C050* pObjectsTxt = sub_000000014029C050(pGame->nItemsTxtVersion, pUnit->dwClassId);
        UNITS_InitializeStaticPath(pUnit, pRoom, nX, nY);
        if (pObjectsTxt->aHasCollision[pUnit->mode])
            sub_000000014027EAC0(pUnit, pRoom, nX, nY);
        D2_ASSERT(pRoom);
        sub_00000001402AA0C0(pUnit, pRoom);
        break;
    }
    case 4:
        if (pUnit->mode == 3)
        {
            UNITS_InitializeStaticPath(pUnit, pRoom, nX, nY);
            sub_000000014027EAC0(pUnit, pRoom, nX, nY);
            if (pRoom)
                sub_00000001402AA0C0(pUnit, pRoom);
        }
        break;
    case 3:
        sub_000000014026BB40(pRoom, nX, nY, pUnit, 0);
        break;
    case 5:
        UNITS_InitializeStaticPath(pUnit, pRoom, nX, nY);
        sub_000000014027EAC0(pUnit, pRoom, nX, nY);
        D2_ASSERT(pRoom);
        sub_00000001402AA0C0(pUnit, pRoom);
        break;
    default:
        D2_ASSERT(false);
        break;
    }
    SUNIT_AddToUnitList(pUnit, pGame);
    if (UNITS_GetRoom(pUnit))
        sub_00000001402AA2B0(pUnit);
    if (!bSkipRoomUpdate)
        UNITS_SetCurrentRoomInvalid(pUnit);
}
