// argument 4 of sub_000000014036AB50 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2UnitStrc;
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short nY;                      // 0x06
    char p08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct StaticPath_14042A880
{
    char p00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char p004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        StaticPath_14042A880* pStaticPath;      // 0x038
    };
    char p040[0x2A];
    unsigned char n6A;             // 0x06A
    char p06B[0xB9];
    unsigned int dwFlagEx;                  // 0x124
};
struct SpawnArgs_1403E4640
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int n2C;                                // 0x2C
    short n30;                              // 0x30
    void* p38;                              // 0x38

    SpawnArgs_1403E4640() {}
};
struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
int sub_000000014036AB50(D2UnitStrc* pUnit, int nArg2, int nArg3, void* pArg4, int* pArg5, int* pArg6, int* pArg7);   // 0x000000014036AB50
// iblis: differs D2UnitStrc is the unit that the definition calls Unit
void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
unsigned char sub_000000014023A290(D2UnitStrc* pUnit, int nX, int nY);   // 0x000000014023A290
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void* Spawn(SpawnArgs_1403E4640* pArgs);   // 0x00000001403E3D80
extern const unsigned char g_000000014163C870[];   // 0x000000014163C870
extern const unsigned char g_0000000141647618[8];   // 0x0000000141647618
extern const signed char g_000000014163C850[];   // 0x000000014163C850
extern const signed char g_000000014163C8F0[];   // 0x000000014163C8F0

inline D2UnitStrc* GetTarget(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_000000014032D070(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    if (!pPath)
        return nullptr;
    D2UnitStrc* pTarget = pPath->pTargetUnit;
    return pTarget != pUnit ? pTarget : nullptr;
}

inline int GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
        return 0;
    }
}

inline int GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}

inline unsigned char GetLayDirection(unsigned char nDirection)
{
    return g_0000000141647618[g_000000014163C870[nDirection] & 7];
}

// Lays an egg: makes the skill's monster on the field behind the unit, seen from its target.
// 0x000000014042A880
int sub_000000014042A880(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill)
{
    if (!sub_0000000140067390(pGame->nItemsTxtVersion, nSkill))
        return 0;
    int nMode;
    // the fourth argument is never read, and the link removed it
    const int nMonster = sub_000000014036AB50(pUnit, 1, nSkill, nullptr, &nMode, nullptr, nullptr);
    if (nMonster < 0)
        return 0;
    D2UnitStrc* pTarget = GetTarget(pGame, pUnit);
    if (!pTarget)
        return 0;
    const int nDirection = GetLayDirection(sub_000000014023A290(pUnit, GetX(pTarget), GetY(pTarget)));
    const int nOffsetX = g_000000014163C850[nDirection];
    const int nOffsetY = g_000000014163C8F0[nDirection];
    const int nX = GetX(pUnit) + nOffsetX;
    const int nY = GetY(pUnit) + nOffsetY;
    pUnit->n6A = 0;
    SpawnArgs_1403E4640 tArgs;
    tArgs.n1C = nMode;
    tArgs.p38 = nullptr;
    tArgs.n20 = 0;
    tArgs.n18 = nMonster;
    tArgs.pRoom = UNITS_GetRoom(pUnit);
    tArgs.n2C = -1;
    tArgs.pGame = pGame;
    tArgs.p10 = nullptr;
    tArgs.n30 = 0;
    tArgs.nX = nX;
    tArgs.nY = nY;
    D2UnitStrc* pMonster = static_cast<D2UnitStrc*>(Spawn(&tArgs));
    if (!pMonster)
        return 0;
    pMonster->dwFlagEx |= 0x4000000;
    return 1;
}
