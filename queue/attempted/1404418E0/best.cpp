struct MonStatsRecord
{
    char unk0x00[0xF0];
    unsigned char nFlags;                   // 0xF0
};
struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
};
struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};
struct AiGeneral
{
    char unk0x00[0x20];
    int nCommand;                           // 0x20
    char unk0x24[0x4];
    unsigned char nVelocity;                // 0x28
};
struct D2MonsterDataStrc
{
    char unk0x00[0x40];
    AiGeneral* pAiGeneral;                  // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x08[0x4];
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
    char unk0x40[0xE4];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct AiData
{
    char unk0x00[0x3C];
    int nTargetId;                          // 0x3C
    int nTargetType;                        // 0x40
};
struct AiParams
{
    AiData* pAiData;                        // 0x00
};

MonStatsRecord* sub_000000014006CB50(unsigned char nVersion, int nIndex);   // 0x000000014006CB50
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nType, int nId);   // 0x00000001403772D0
int sub_00000001404130C0(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001404130C0
int sub_000000014042CC10(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, unsigned char nVelocity, int nArg6, unsigned short nArg7);   // 0x000000014042CC10
void sub_000000014042D400(void* pGame, void* pSource, D2UnitStrc* pUnit, unsigned char nFlag, unsigned short nArg5);   // 0x000000014042D400

inline int UNITS_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwFlags & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return 1;
        return 0;
    }
}

inline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? pUnit->pDynamicPath->wPosX : 0;
    }
}

inline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? pUnit->pDynamicPath->wPosY : 0;
    }
}

inline AiGeneral* AIUTIL_GetAiGeneral(D2UnitStrc* pUnit)
{
    return pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData ? pUnit->pMonsterData->pAiGeneral : nullptr;
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline int MONSTATS_HasFlag(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    MonStatsRecord* pRecord = sub_000000014006CB50(pGame->nItemsTxtVersion, UNITS_GetClassId(pUnit));
    if (!pRecord)
        return 0;
    return pRecord->nFlags & 4;
}

// Sends a monster to the unit it keeps in its ai data: a walk when it stands in between, a run when it is far away.
// 1 when the monster was sent.
// 0x00000001404418E0
int sub_00000001404418E0(D2GameStrc* pGame, D2UnitStrc* pUnit, AiParams* pParams)
{
    AiData* pAiData = pParams->pAiData;
    if (pAiData->nTargetId == -1)
        return 0;
    if (!MONSTATS_HasFlag(pGame, pUnit))
    {
        pAiData->nTargetId = -1;
        return 0;
    }
    D2UnitStrc* pTarget = sub_00000001403772D0(pGame, pAiData->nTargetType, pAiData->nTargetId);
    if (UNITS_IsDead(pTarget))
    {
        pAiData->nTargetId = -1;
        return 0;
    }
    const int nDistance = sub_00000001404130C0(pUnit, pTarget);
    if (nDistance <= 1)
    {
        if (pAiData->nTargetType != 0)
            return 0;
        if (pUnit)
        {
            AIUTIL_GetAiGeneral(pUnit)->nVelocity = 19;
            if (sub_000000014042CC10(pGame, pUnit, UNITS_GetX(pTarget), UNITS_GetY(pTarget), 19, 0, 4))
                return 1;
        }
        sub_000000014042D400(pGame, pUnit, pTarget, 19, 0);
        return 1;
    }
    else
    {
        if (nDistance <= 20)
            return 0;
        AiGeneral* pAiGeneral = AIUTIL_GetAiGeneral(pUnit);
        pAiGeneral->nCommand = 7;
        pAiGeneral->nVelocity = 40;
        sub_000000014042D400(pGame, pUnit, pTarget, 19, 0);
        return 1;
    }
}
