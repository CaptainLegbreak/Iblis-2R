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

struct D2MissileDataStrc
{
    char unk0x00[0xC];
    short nSkill;                           // 0x0C
    short nLevel;                           // 0x0E
    char unk0x10[0xC];
    unsigned int dwFlags;                   // 0x1C
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x08[0x8];
    D2MissileDataStrc* pMissileData;        // 0x010
    char unk0x18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
    char unk0x40[0xA8];
    int nOwnerType;                         // 0x0E8
    int nOwnerId;                           // 0x0EC
    char unk0xF0[0x38];
    unsigned int dwFlagEx2;                 // 0x128
    int dwOwnerGUID;                        // 0x12C
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2MissileStrc
{
    unsigned int dwFlags;                   // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* pOrigin;                    // 0x10
    D2UnitStrc* pTarget;                    // 0x18
    int nMissile;                           // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nTargetX;                           // 0x2C
    int nTargetY;                           // 0x30
    int nGfx;                               // 0x34
    int nVelocity;                          // 0x38
    int nSkill;                             // 0x3C
    int nSkillLevel;                        // 0x40
    int nLoops;                             // 0x44
    char unk0x48[0x20];
    int castId;                             // 0x68
    char unk0x6C[0x4];
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    char unk0x78[0x20];
};
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pMissileParams);   // 0x0000000140407790
struct Record_1400DD730
{
    char unk0x00[0x3A];
    short wSubMissile[3];                   // 0x3A
    char unk0x40[0x168];
    unsigned char nSubLoops;                // 0x1A8
};
Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x00000001403772D0
int sub_00000001403F17D0(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x00000001403F17D0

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

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit || !(pUnit->dwFlagEx2 & 0x400))
        return nullptr;
    return sub_00000001403772D0(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}

inline D2MissileDataStrc* MISSILE_GetData(D2UnitStrc* pMissile)
{
    return pMissile->dwUnitType == 3 ? pMissile->pMissileData : nullptr;
}

inline int MISSILE_CheckFlag(D2UnitStrc* pMissile, unsigned int dwFlag)
{
    D2MissileDataStrc* pData = MISSILE_GetData(pMissile);
    return pData ? pData->dwFlags & dwFlag : 0;
}

inline void MISSILE_SetFlag(D2UnitStrc* pMissile, unsigned int dwFlag, int bSet)
{
    if (D2MissileDataStrc* pData = MISSILE_GetData(pMissile))
    {
        const unsigned int dwFlags = pData->dwFlags;
        if (bSet)
            pData->dwFlags = dwFlags | dwFlag;
        else
            pData->dwFlags = dwFlags & ~dwFlag;
    }
}

inline int MISSILE_GetSkill(D2UnitStrc* pMissile)
{
    D2MissileDataStrc* pData = MISSILE_GetData(pMissile);
    return pData ? pData->nSkill : 0;
}

inline int MISSILE_GetLevel(D2UnitStrc* pMissile)
{
    D2MissileDataStrc* pData = MISSILE_GetData(pMissile);
    return pData ? pData->nLevel : 0;
}

inline D2UnitStrc* MISSMODE_CreateSubMissile(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pMissile, int nMissileId, int nSkill, int nLevel, int nLoops, int nCastId)
{
    D2MissileStrc tParams = {};
    tParams.dwFlags = 1;
    if (nLoops)
    {
        tParams.dwFlags |= 8;
        tParams.nLoops = nLoops;
    }
    tParams.pOwner = pOwner;
    tParams.nMissile = nMissileId;
    tParams.nX = UNITS_GetXPosition(pMissile);
    tParams.nY = UNITS_GetYPosition(pMissile);
    tParams.nSkill = nSkill;
    tParams.nSkillLevel = nLevel;
    tParams.castId = nCastId;
    return Create(pGame, &tParams);
}

// Fire storm and the like: leaves the first sub-missile once in every new subtile.
// 0x0000000140402430
int MISSMODE_SrvDo23_24_SuccFireBall_FirestormMaker(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
        return 2;
    const Record_1400DD730* pMissilesTxtRecord = sub_00000001400DD730(pGame->nItemsTxtVersion, pMissile->dwClassId);
    if (!pMissilesTxtRecord || pMissilesTxtRecord->wSubMissile[0] < 0)
        return 2;
    if (!MISSILE_CheckFlag(pMissile, 4))
    {
        if (MISSMODE_CreateSubMissile(pGame, pOwner, pMissile, pMissilesTxtRecord->wSubMissile[0], MISSILE_GetSkill(pMissile), MISSILE_GetLevel(pMissile), pMissilesTxtRecord->nSubLoops, pMissile->dwOwnerGUID))
            MISSILE_SetFlag(pMissile, 4, 1);
    }
    return sub_00000001403F17D0(pGame, pMissile);
}
