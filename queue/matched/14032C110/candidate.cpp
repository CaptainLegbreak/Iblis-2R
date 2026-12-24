#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActStrc;
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nItemsTxtVersion;         // 0x0106
    char unk0x0107[0x89];
    D2ActStrc** actII;                      // 0x0190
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
    char unk0x4C[0x10];
    int nMode;                              // 0x5C
};
struct D2ItemDataStrc
{
    char unk0x00[0x30];
    int nExpireFrame;                       // 0x30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    unsigned int mode;                      // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
    unsigned char nAct;                     // 0x018
    char unk0x19[0x7];
    D2ActStrc* pDrlgAct;                    // 0x020
    char unk0x28[0x10];
    union
    {
        D2StaticPathStrc* pStaticPath;      // 0x038
        D2DynamicPathStrc* pDynamicPath;    // 0x038
    };
    char unk0x40[0xE8];
    unsigned int secondaryFlags;            // 0x128
};
struct D2TxtRecord_0000000140254330
{
    char unk0x00[0xE0];
    unsigned char aHasCollision[8];         // 0xE0
};
struct Unit;
struct Game;
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x0000000140212520
void sub_0000000140224CC0(D2ActiveRoomStrc* pRoom, int nX, int nY, D2UnitStrc* pUnit, int nUnused);   // 0x0000000140224CC0
void sub_00000001402C5730(Game* game, Unit* unit, int nArg3, int nArg4);   // 0x00000001402C5730
void sub_000000014035ED70(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY);   // 0x000000014035ED70
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void sub_000000014035F140(Game* pGame, Unit* pUnit, unsigned char bForce);   // 0x000000014035F140
void sub_000000014032C630(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032C630
D2TxtRecord_0000000140254330* sub_0000000140254330(unsigned char, unsigned int);   // 0x0000000140254330
void sub_0000000140237B70(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140237B70
void sub_0000000140262350(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom);   // 0x0000000140262350
struct Object_1402249F0;
struct Object_00000001402258C0;
void sub_00000001402249F0(Object_1402249F0* pThis);   // 0x00000001402249F0
void sub_0000000140223CB0(Object_00000001402258C0* pObject, int nMode);   // 0x0000000140223CB0
void sub_0000000140225D80(D2DynamicPathStrc* pPath, int nFlags);   // 0x0000000140225D80
int ITEMS_GetGroundRemovalTime(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x00000001402E7340
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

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

inline void UNITS_SetDynamicPath(D2UnitStrc* pUnit, D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    pUnit->pDynamicPath = pPath;
}
__forceinline void UNITS_FreeDynamicPath(D2UnitStrc* pUnit)
{
    sub_00000001402249F0(reinterpret_cast<Object_1402249F0*>(pUnit->pDynamicPath));
    UNITS_SetDynamicPath(pUnit, nullptr);
}
__forceinline void UNITS_SetCorpseCollision(D2UnitStrc* pUnit)
{
    sub_0000000140223CB0(reinterpret_cast<Object_00000001402258C0*>(pUnit), 1);
    UNITS_GetDynamicPath(pUnit)->nMode = 5;
    sub_0000000140225D80(UNITS_GetDynamicPath(pUnit), 0x8000);
}
inline bool MONSTERS_IsDead(const D2UnitStrc* pUnit)
{
    return pUnit->dwUnitType == 1 && (pUnit->mode == 0 || pUnit->mode == 12);
}

// Puts a unit that is in the game's list already back at a place: its path, its collision, its room.
// 0x000000014032C110
void SUNIT_Restore(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    D2_ASSERT(pGame);
    D2_ASSERT(pUnit);
    const unsigned char nAct = DATATBLS_GetActFromLevel(pGame->nItemsTxtVersion, DUNGEON_GetLevelIdFromRoom(pRoom));
    UNITS_SetAct(pUnit, nAct, pGame->actII[nAct]);
    pUnit->secondaryFlags &= ~0x100;
    switch (pUnit->dwUnitType)
    {
    case 0:
        UNITS_FreeDynamicPath(pUnit);
        sub_0000000140224CC0(pRoom, nX, nY, pUnit, 0);
        sub_00000001402C5730(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), nX, nY);
        if (pUnit->mode == 17 || pUnit->mode == 0)
            UNITS_SetCorpseCollision(pUnit);
        break;
    case 1:
        UNITS_FreeDynamicPath(pUnit);
        sub_0000000140224CC0(pRoom, nX, nY, pUnit, 0);
        sub_000000014035ED70(pGame, pUnit, nX, nY);
        if (SUNIT_RoomHasClients(pUnit))
            sub_000000014035F140(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), 0);
        else
            // nullptr: the callee never reads it, and what the original passes is not known.
            sub_000000014032C630(nullptr, pUnit);
        if (MONSTERS_IsDead(pUnit))
            UNITS_SetCorpseCollision(pUnit);
        break;
    case 2:
    {
        D2TxtRecord_0000000140254330* pObjectsTxt = sub_0000000140254330(pGame->nItemsTxtVersion, pUnit->dwClassId);
        UNITS_InitializeStaticPath(pUnit, pRoom, nX, nY);
        if (pObjectsTxt->aHasCollision[pUnit->mode])
            sub_0000000140237B70(pUnit, pRoom, nX, nY);
        sub_0000000140262350(pUnit, pRoom);
        break;
    }
    case 4:
        if (pUnit->mode == 3)
        {
            UNITS_InitializeStaticPath(pUnit, pRoom, nX, nY);
            sub_0000000140237B70(pUnit, pRoom, nX, nY);
            sub_0000000140262350(pUnit, pRoom);
            pUnit->pItemData->nExpireFrame = ITEMS_GetGroundRemovalTime(pGame, pUnit);
        }
        break;
    case 3:
        UNITS_FreeDynamicPath(pUnit);
        sub_0000000140224CC0(pRoom, nX, nY, pUnit, 0);
        break;
    case 5:
        UNITS_InitializeStaticPath(pUnit, pRoom, nX, nY);
        sub_0000000140237B70(pUnit, pRoom, nX, nY);
        sub_0000000140262350(pUnit, pRoom);
        break;
    default:
        D2_ASSERT(false);
        break;
    }
    if (UNITS_GetRoom(pUnit))
        sub_0000000140262540(pUnit);
    UNITS_SetCurrentRoomInvalid(pUnit);
}
