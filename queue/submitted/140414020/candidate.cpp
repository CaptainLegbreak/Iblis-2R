// After Iblis-Codex's AIUTIL_TargetCallback_SelectHostileTarget (1.14d, Source/D2Game/Ai/AiUtil.cpp).
// The helpers defined inline have no call here: the link inlined them.
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2AiControlStrc
{
    char unk0x00[0x38];
    unsigned short nAiFlags;                // 0x38
};
struct D2MonsterDataStrc
{
    char unk0x00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int mode;                         // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;
    };
    char unk0x40[0x17D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2GameStrc;
struct D2RoomStrc_1402E72C0;
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2RoomStrc_1402E72C0* data;             // 0x18
};
struct D2LogicalSubsetStrc
{
    char unk0x00[0x28];
    int nCoordListIndex;                    // 0x28
};
struct Record_14006CAE0
{
    char unk0x00[0x89];
    unsigned char nThreat;                  // 0x89
};
struct D2AiTargetSearchArgsStrc
{
    D2UnitStrc* pTarget;                    // 0x00
    D2UnitStrc* pAlternativeTarget;         // 0x08
    char unk0x10[0x08];
    int nDistance;                          // 0x18
    int nAlternativeDistance;               // 0x1C
    int nMaxDistance;                       // 0x20
    char unk0x24[0x04];
    int nAreaTile;                          // 0x28
    char unk0x2C[0x04];
    unsigned char bCheckTargetCollision;    // 0x30
};

int sub_0000000140413FB0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, void* pCallbackArg);   // 0x0000000140413FB0
// iblis: differs the same objects, seen through the types this unit names
int sub_00000001404130C0(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001404130C0
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
int sub_0000000140282EB0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMask);   // 0x0000000140282EB0
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x0000000140255080
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
D2LogicalSubsetStrc* sub_00000001402E72C0(D2RoomStrc_1402E72C0* pDrlgRoom, int nX, int nY);   // 0x00000001402E72C0

inline int AIUTIL_GetThreat(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return 14;
    case 1:
    {
        Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nItemsTxtVersion, pUnit->dwClassId);
        if (!pRecord)
            return 0;
        return pRecord->nThreat;
    }
    default:
        return 0;
    }
}
inline D2AiControlStrc* AIGENERAL_GetAiControlFromUnit(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pAiControl;
    return 0;
}
inline int MONSTERS_IsDead(D2UnitStrc* pMonster)
{
    const int nUnitType = pMonster ? pMonster->dwUnitType : 6;
    if (nUnitType != 1)
        return 0;
    return pMonster->mode == 0 || pMonster->mode == 12;
}
inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}
inline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}
inline int DRLGLOGIC_GetRoomCoordListIndex(D2RoomStrc_1402E72C0* pDrlgRoom, int nX, int nY)
{
    D2LogicalSubsetStrc* pSubset = sub_00000001402E72C0(pDrlgRoom, nX / 5, nY / 5);
    if (pSubset)
        return pSubset->nCoordListIndex;
    return -1;
}
inline int DUNGEON_GetCoordListIndex(D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    D2ActiveRoomStrc* pFoundRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
    if (!pFoundRoom)
        return 0;
    return DRLGLOGIC_GetRoomCoordListIndex(pFoundRoom->data, nX, nY);
}

// Keeps the nearest hostile target in reach (and the nearest harmless one apart); a monster that stands in the way
// in the same area tile is flagged instead.
// 0x0000000140414020
D2UnitStrc* AIUTIL_TargetCallback_SelectHostileTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, void* pCallbackArg)
{
    D2AiTargetSearchArgsStrc* pArg = (D2AiTargetSearchArgsStrc*)pCallbackArg;

    if (sub_0000000140413FB0(pGame, pUnit, pTarget, pCallbackArg))
    {
        const int nDistance = sub_00000001404130C0(pTarget, pUnit);
        if (nDistance > pArg->nMaxDistance)
            return 0;

        const int nThreat = AIUTIL_GetThreat(pTarget);
        if (nThreat > 1)
        {
            if (nDistance >= pArg->nDistance)
                return 0;
        }
        else if (nDistance >= pArg->nAlternativeDistance)
        {
            return 0;
        }
        // non-original, no code: a test that leaves nothing behind, which settles the target's register
        if (pArg->pAlternativeTarget && pGame)
        {
            for (int nOnce = 1; nOnce; --nOnce)
            {
            }
        }

        if (pArg->bCheckTargetCollision && sub_0000000140282EB0(pTarget, pUnit, 4))
            return 0;

        if (nThreat > 1)
        {
            pArg->pTarget = pTarget;
            pArg->nDistance = nDistance;
        }
        else
        {
            pArg->pAlternativeTarget = pTarget;
            pArg->nAlternativeDistance = nDistance;
        }
        return 0;
    }

    if (pTarget && pTarget->dwUnitType == 1 && (!pUnit || pUnit->dwUnitType != 0) && !STATLIST_GetUnitAlignment(pUnit) && pArg->bCheckTargetCollision && !MONSTERS_IsDead(pTarget))
    {
        D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnit(pTarget);
        if ((pAiControl->nAiFlags & 8) && pArg->nAreaTile == DUNGEON_GetCoordListIndex(UNITS_GetRoom(pTarget), CLIENTS_GetUnitX(pTarget), CLIENTS_GetUnitY(pTarget)))
        {
            pAiControl->nAiFlags |= 8;
            pArg->bCheckTargetCollision = 0;
        }
    }

    return 0;
}
