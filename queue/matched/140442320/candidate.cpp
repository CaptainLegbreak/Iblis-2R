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

struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    void* pUnitData;                              // 0x010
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
struct Record_14006CAE0
{
    char unk0x00[0x3C];
    unsigned char nFlags3C;                 // 0x3C
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
struct Record14029FB60
{
    char unk0x00[0x3F];
    unsigned char nMonSpcWalk;              // 0x3F
};
Record14029FB60* sub_000000014029FB60(unsigned char nSlot, int nId);   // 0x000000014029FB60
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
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0

struct D2AiTickParamStrc
{
    char unk0x00[0x10];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x8];
    int nTargetDistance;                    // 0x20
};

struct AiTacticsTargetSearch
{
    D2UnitStrc* pTarget;                    // 0x00
    char unk0x08[0x10];
    int nDistance;                          // 0x18
    char unk0x1C[0xC];
    D2UnitStrc* pExcludedUnit;              // 0x28
    char unk0x30[0x38];
};

int sub_0000000140441CD0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam);   // 0x0000000140441CD0
int sub_0000000140441E50(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam);   // 0x0000000140441E50
int sub_00000001404134B0(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001404134B0
void sub_0000000140414A50(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pContext, void* pfnCallback, int nFlag);   // 0x0000000140414A50
int sub_000000014042CEE0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMaxDistance);   // 0x000000014042CEE0

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    return pRoom->data->pLevel->nLevelId;
}

inline int MONSTERS_TestModeFlag2(unsigned char nVersion, int nClassId)
{
    Record_14006CAE0* pRecord = sub_000000014006CAE0(nVersion, nClassId);
    if (!pRecord)
        return 0;
    return pRecord->nFlags3C & 2;
}

inline int MONSTERS_TestStatsFlag4(unsigned char nVersion, int nClassId)
{
    Linked_14006CB50* pRecord = sub_000000014006CB50(nVersion, nClassId);
    if (!pRecord)
        return 0;
    return pRecord->aModeBits[0] & 4;
}

// What a monster does before its own AI: a taunt, a special walk when its target is farther than the level's limit,
// or another target.
// 0x0000000140442320
int AITHINK_HandleMonsterAiPreActions(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    if (!pAiTickParam->pTarget)
        return 0;
    if (sub_0000000140441CD0(pGame, pUnit, pAiTickParam))
        return 1;
    if (sub_0000000140441E50(pGame, pUnit, pAiTickParam))
        return 1;
    if (!MONSTERS_TestModeFlag2(pGame->nItemsTxtVersion, UNITS_GetClassId(pUnit)))
        return 0;
    if (!MONSTERS_TestStatsFlag4(pGame->nItemsTxtVersion, UNITS_GetClassId(pUnit)))
        return 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return 0;
    const unsigned int nMonSpcWalk = sub_000000014029FB60(pGame->nItemsTxtVersion, DUNGEON_GetLevelIdFromRoom(pRoom))->nMonSpcWalk;
    if (nMonSpcWalk == 0 || static_cast<unsigned int>(pAiTickParam->nTargetDistance) <= nMonSpcWalk)
        return 0;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    if (sub_00000001404134B0(pUnit, pTarget))
        return 0;
    AiTacticsTargetSearch tSearch;
    tSearch.pTarget = nullptr;
    tSearch.nDistance = 0x7FFFFFFF;
    tSearch.pExcludedUnit = pTarget;
    sub_0000000140414A50(pGame, pUnit, &tSearch, nullptr, 9);
    if (!tSearch.pTarget)
    {
        sub_000000014042CEE0((D2GameStrc*)pGame, (D2UnitStrc*)pUnit, 4);
        return 1;
    }
    pAiTickParam->pTarget = tSearch.pTarget;
    pAiTickParam->nTargetDistance = tSearch.nDistance;
    return 0;
}
