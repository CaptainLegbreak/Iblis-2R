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
    int dwUnitType;                         // 0x000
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
    int dwOwnerGUID;                        // 0x12C
};
struct D2GameStrc;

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
    char unk0x44[0x2C];
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    char unk0x78[0x20];
};
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pMissileParams);   // 0x0000000140407790
D2UnitStrc* sub_00000001403AF750(D2GameStrc* pGame, int nMissileId, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nCastId, int nX, int nY, int nTargetX, int nTargetY, int nFlags);   // 0x00000001403AF750
int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001403B4750

inline int UNITS_GetOwnerGUID(D2UnitStrc* pUnit)
{
    unsigned int nId = -1;
    if (pUnit)
        nId = pUnit->dwOwnerGUID;
    return nId;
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
        return pUnit->pDynamicPath ? pUnit->pDynamicPath->wPosY : 0;
    }
}

// Fires nMissiles missiles from the unit at its target, each with its index as the init argument. With bFirst set, the
// first one goes out on its own.
// 0x00000001404673E0
int SKILLS_CreateIndexedMissiles(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMissiles, int nMissileId, int nSkillId, int nSkillLevel, int bFirst)
{
    if (bFirst)
    {
        sub_00000001403AF750(pGame, nMissileId, pUnit, nSkillId, nSkillLevel, UNITS_GetOwnerGUID(pUnit), 0, 0, 0, 0, 0);
        --nMissiles;
        if (nMissiles <= 0)
            return 1;
    }
    D2MissileStrc tParams = {};
    tParams.dwFlags = 0x21;
    tParams.pOwner = pUnit;
    tParams.nX = UNITS_GetXPosition(pUnit);
    tParams.nY = UNITS_GetYPosition(pUnit);
    tParams.nSkill = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nMissile = nMissileId;
    tParams.nInitFunc = 1;
    if (sub_00000001403B4750(pGame, pUnit, &tParams.nTargetX, &tParams.nTargetY))
    {
        for (int i = 0; i < nMissiles; ++i)
        {
            tParams.nInitArg = i;
            Create(pGame, &tParams);
        }
    }
    return 1;
}
