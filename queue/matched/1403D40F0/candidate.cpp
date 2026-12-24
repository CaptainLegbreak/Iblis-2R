// The helpers defined inline have no call here: the link inlined them.

struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2MonsterDataStrc
{
    char unk0x00[0x68];
    int nState;                             // 0x70
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;                          // 0x010
    char unk0x18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2UnitStaticPathStrc* pStaticPath;  // 0x038
    };
    char unk0x40[0xEC];
    int nCastId;                            // 0x12C
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct Linked_140067150
{
    char unk0x00[0xF0];
    unsigned char aModeBits[1];             // 0xF0
};
Linked_140067150* sub_0000000140067150(unsigned char nVersion, int nIndex);   // 0x0000000140067150
struct D2ActiveRoomStrc;
struct Room_140263330;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
D2UnitStrc* sub_00000001403BC8A0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pTargetArgs, int* pDistance, void* pSearchArgs, unsigned char nFlags);   // 0x00000001403BC8A0
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x0000000140226030
int sub_0000000140264150(Room_140263330* pRoom, int nX, int nY, int nMode, int nMask);   // 0x0000000140264150
int sub_00000001403D5110(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMaxDistance);   // 0x00000001403D5110
void sub_00000001403D47E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDelay);   // 0x00000001403D47E0
void sub_00000001403D48B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDelay);   // 0x00000001403D48B0

inline bool MONSTERS_IsInState3Or19(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return false;
    switch (pUnit->pMonsterData->nState)
    {
    case 3:
    case 19:
        return true;
    default:
        return false;
    }
}

inline int MONSTERS_TestStatsFlag4(unsigned char nVersion, int nClassId)
{
    Linked_140067150* pRecord = sub_0000000140067150(nVersion, nClassId);
    if (!pRecord)
        return 0;
    return pRecord->aModeBits[0] & 4;
}

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

// Finds a target for the monster. Without one it starts walking when it stands somewhere it should leave, else it
// idles for a time taken from the distance.
// 0x00000001403D40F0
D2UnitStrc* AITACTICS_FindTargetOrIdle(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pTargetArgs, int bChangeMode, int* pDistance, void* pSearchArgs, unsigned char nFlags)
{
    D2UnitStrc* pTarget = sub_00000001403BC8A0(pGame, pUnit, pTargetArgs, pDistance, pSearchArgs, nFlags);
    if (pTarget)
        return pTarget;
    if (MONSTERS_IsInState3Or19(pUnit) && MONSTERS_TestStatsFlag4(pGame->nItemsTxtVersion, pUnit->dwClassId))
    {
        sub_00000001403D5110((D2GameStrc*)pGame, (D2UnitStrc*)pUnit, 5);
        return nullptr;
    }
    const int nPattern = PATH_GetUnitCollisionPattern(pUnit);
    const int nY = UNITS_GetYPosition(pUnit);
    const int nX = UNITS_GetXPosition(pUnit);
    Room_140263330* pRoom = reinterpret_cast<Room_140263330*>(UNITS_GetRoom(pUnit));
    if (sub_0000000140264150(pRoom, nX, nY, nPattern, 0x40) && MONSTERS_TestStatsFlag4(pGame->nItemsTxtVersion, pUnit->dwClassId))
    {
        sub_00000001403D5110((D2GameStrc*)pGame, (D2UnitStrc*)pUnit, 5);
        return nullptr;
    }

    int nFrames = *pDistance;
    if (nFrames >= 35)
        nFrames = 25;
    else if (nFrames < 25)
        nFrames = 10;
    else
        nFrames -= 10;
    if (bChangeMode)
        sub_00000001403D47E0(pGame, pUnit, nFrames);
    else
        sub_00000001403D48B0(pGame, pUnit, nFrames);
    return nullptr;
}
