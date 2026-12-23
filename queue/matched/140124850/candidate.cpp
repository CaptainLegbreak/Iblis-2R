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
    char unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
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
    char unk0x44[0x24];
    int castId;                             // 0x68
    char unk0x6C[0x4];
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    char unk0x78[0x20];
};
void* sub_00000001401316E0(D2MissileStrc* pMissile, int nValue);   // 0x00000001401316E0

struct ClientMissileBarrage_140124850
{
    D2UnitStrc* pOwner;                     // 0x00
    D2UnitStrc* pOrigin;                    // 0x08
    int nSkillId;                           // 0x10
    int nSkillLevel;                        // 0x14
    int nMaxTargets;                        // 0x18
    int nMissileId;                         // 0x1C
    int nCastId;                            // 0x20
};

struct ClientAuraCallback_140124850
{
    D2UnitStrc* pUnit;                      // 0x00
    int nTargets;                           // 0x08
    const ClientMissileBarrage_140124850* pArgs;      // 0x10
};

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

// The client's aura callback: sends the caller's missile at the target, up to the number of targets it asked for.
// 0x0000000140124850
int sub_0000000140124850(const ClientAuraCallback_140124850* pAuraCallback, D2UnitStrc* pTarget)
{
    const ClientMissileBarrage_140124850* pArgs = pAuraCallback->pArgs;
    if (pAuraCallback->nTargets >= pArgs->nMaxTargets)
        return 0;
    D2MissileStrc tParams = {};
    tParams.dwFlags = 0x20;
    tParams.pOwner = pArgs->pOwner;
    tParams.pOrigin = pArgs->pOrigin;
    tParams.nSkill = pArgs->nSkillId;
    tParams.nSkillLevel = pArgs->nSkillLevel;
    tParams.castId = pArgs->nCastId;
    tParams.nMissile = pArgs->nMissileId;
    tParams.nTargetX = UNITS_GetXPosition(pTarget);
    tParams.nTargetY = UNITS_GetYPosition(pTarget);
    sub_00000001401316E0(&tParams, 0);
    return 1;
}
