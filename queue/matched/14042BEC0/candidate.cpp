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
    char unk0x00[0x70];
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

struct Linked_14006CB50
{
    char unk0x00[0xF0];
    unsigned char aModeBits[1];             // 0xF0
};
Linked_14006CB50* sub_000000014006CB50(unsigned char nVersion, int nIndex);   // 0x000000014006CB50
struct D2ActiveRoomStrc;
struct Room_1402AB0A0;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2UnitStrc* sub_0000000140414D20(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pTargetArgs, int* pDistance, void* pSearchArgs, unsigned char nFlags);   // 0x0000000140414D20
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x000000014026CF30
int sub_00000001402ABEC0(Room_1402AB0A0* pRoom, int nX, int nY, int nMode, int nMask);   // 0x00000001402ABEC0
int sub_000000014042CEE0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMaxDistance);   // 0x000000014042CEE0
void sub_000000014042C5B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDelay);   // 0x000000014042C5B0
void sub_000000014042C680(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDelay);   // 0x000000014042C680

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
    Linked_14006CB50* pRecord = sub_000000014006CB50(nVersion, nClassId);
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
// 0x000000014042BEC0
D2UnitStrc* AITACTICS_FindTargetOrIdle(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pTargetArgs, int bChangeMode, int* pDistance, void* pSearchArgs, unsigned char nFlags)
{
    D2UnitStrc* pTarget = sub_0000000140414D20(pGame, pUnit, pTargetArgs, pDistance, pSearchArgs, nFlags);
    if (pTarget)
        return pTarget;
    if (MONSTERS_IsInState3Or19(pUnit) && MONSTERS_TestStatsFlag4(pGame->nItemsTxtVersion, pUnit->dwClassId))
    {
        sub_000000014042CEE0((D2GameStrc*)pGame, (D2UnitStrc*)pUnit, 5);
        return nullptr;
    }
    const int nPattern = PATH_GetUnitCollisionPattern(pUnit);
    const int nY = UNITS_GetYPosition(pUnit);
    const int nX = UNITS_GetXPosition(pUnit);
    Room_1402AB0A0* pRoom = reinterpret_cast<Room_1402AB0A0*>(UNITS_GetRoom(pUnit));
    if (sub_00000001402ABEC0(pRoom, nX, nY, nPattern, 0x40) && MONSTERS_TestStatsFlag4(pGame->nItemsTxtVersion, pUnit->dwClassId))
    {
        sub_000000014042CEE0((D2GameStrc*)pGame, (D2UnitStrc*)pUnit, 5);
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
        sub_000000014042C5B0(pGame, pUnit, nFrames);
    else
        sub_000000014042C680(pGame, pUnit, nFrames);
    return nullptr;
}
