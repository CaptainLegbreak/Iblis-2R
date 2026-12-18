// 0x00000001402B65F0  D2Client\src\Skills\SkillsWar.cpp
// D2R-only (Warlock). Creates a client missile from a unit toward a target's position, with the missile, its start
// position, skill and level from a parameter block. Missile and path names follow D2MOO (MIT); layout is x64
// (D2MissileStrc as in the verified 0x140522CD0).

struct D2DynamicPathStrc;
struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                            // +0x10
    int nY;                                            // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                           // +0x00
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
    };
};

struct D2MissileStrc
{
    unsigned int dwFlags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* pTarget;
    int nMissile;
    int nX;
    int nY;
    int nTargetX;
    int nTargetY;
    int nGfxArg;
    int nVelocity;
    int nSkill;
    int nSkillLevel;
    unsigned char pad0044[0x54];
};

struct WarlockMissileArgs
{
    D2UnitStrc* pOrigin;                               // +0x00
    int nX;                                            // +0x08
    int nY;                                            // +0x0C
    int nSkillLevel;                                   // +0x10
    int nSkill;                                        // +0x14
    int nMissile;                                      // +0x18
};

int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
D2UnitStrc* sub_00000001401B7760_CreateMissile(D2MissileStrc* pParams, int nUnused);   // 0x00000001401B7760

// 0x00000001402B65F0
void sub_00000001402B65F0_CreateMissileAtTarget(D2UnitStrc* pUnit, D2UnitStrc* pTarget, const WarlockMissileArgs* pArgs)
{
    if (!pTarget || !pArgs)
    {
        return;
    }

    int nTargetX;
    switch (static_cast<int>(pTarget->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        nTargetX = pTarget->pStaticPath->nX;
        break;
    default:
        nTargetX = pTarget->pDynamicPath ? PATH_GetXPosition(pTarget->pDynamicPath) : 0;
        break;
    }

    int nTargetY = 0;
    switch (pTarget->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        nTargetY = pTarget->pStaticPath->nY;
        break;
    default:
        if (pTarget->pDynamicPath)
        {
            nTargetY = PATH_GetYPosition(pTarget->pDynamicPath);
        }
        break;
    }

    D2MissileStrc tParams{};
    tParams.dwFlags = 0x421;
    tParams.pOwner = pUnit;
    tParams.pOrigin = pArgs->pOrigin;
    tParams.nX = pArgs->nX;
    tParams.nY = pArgs->nY;
    tParams.nSkill = pArgs->nSkill;
    tParams.nSkillLevel = pArgs->nSkillLevel;
    tParams.nMissile = pArgs->nMissile;
    tParams.nTargetX = nTargetX;
    tParams.nTargetY = nTargetY;
    sub_00000001401B7760_CreateMissile(&tParams, 0);
}
