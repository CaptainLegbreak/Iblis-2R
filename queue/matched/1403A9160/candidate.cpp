extern "C" float ceilf(float);   // 0x0000000141518C38

struct Game;
struct D2DynamicPathStrc { unsigned short wOffsetX, wPosX, wOffsetY, wPosY; };
struct D2StaticPathStrc { char pad00[0x10]; int nX, nY; };
struct MissileData { char pad00[0x14]; float flCurrentFrame; };
struct Unit
{
    int dwUnitType, dwClassId;
    unsigned int dwUnitId;
    int mode;
    MissileData* pMissileData;              // 0x10
    char pad18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;          // 0x38
        D2StaticPathStrc* pStaticPath;
    };
};
struct D2AreaEffectStrc
{
    unsigned int flags;                     // 0x00
    Unit* unit;                             // 0x08
    int skill;                              // 0x10
    int x;                                  // 0x14
    int y;                                  // 0x18
    int param;                              // 0x1C
    int level;                              // 0x20
    int callbackParam;                      // 0x24
    int unknown28;                          // 0x28
    int unknown2C;                          // 0x2C
    int (*callback)(Game*, Unit*, Unit*, int);   // 0x30
};
int sub_00000001403A9100(Game* game, Unit* unit, Unit* target, int value);   // 0x00000001403A9100
int sub_00000001403A9130(Game* game, Unit* unit, Unit* target, int value);   // 0x00000001403A9130
struct Effect;
void ApplyArea(Game*, Effect*);   // 0x0000000140369880
int sub_0000000140399200(Game* pGame, Unit* pMissile);   // 0x0000000140399200

inline int UNITS_GetUnitType(const Unit* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline int MISSILE_GetCurrentFrame(Unit* pUnit)
{
    if (UNITS_GetUnitType(pUnit) != 3)
        return 0;
    MissileData* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return (int)ceilf(pData->flCurrentFrame / 40.0f);
}

inline int MISSMODE_GetUnitX(Unit* pUnit)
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

inline int MISSMODE_GetUnitY(Unit* pUnit)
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

inline void SKILLS_ApplyAreaEffectAtCoordinates(Game* pGame, unsigned int dwFlags, int nX, int nY, Unit* pUnit, int nSkill, int nLevel, int (*pfCallback)(Game*, Unit*, Unit*, int))
{
    D2AreaEffectStrc tEffect = {};
    tEffect.flags = dwFlags;
    tEffect.x = nX;
    tEffect.y = nY;
    tEffect.unit = pUnit;
    tEffect.skill = nSkill;
    tEffect.level = nLevel;
    tEffect.callback = pfCallback;
    ApplyArea(pGame, reinterpret_cast<Effect*>(&tEffect));
}



// 0x00000001403A9160
int MISSMODE_SrvDo19_RadamentDeath(Game* pGame, Unit* pMissile)
{
    const int nCurrentFrame = MISSILE_GetCurrentFrame(pMissile);
    if (nCurrentFrame > 1 && nCurrentFrame < 25)
        SKILLS_ApplyAreaEffectAtCoordinates(pGame, 0x3002, MISSMODE_GetUnitX(pMissile), MISSMODE_GetUnitY(pMissile), pMissile, 124, 1, sub_00000001403A9100);
    else if (nCurrentFrame == 1)
        SKILLS_ApplyAreaEffectAtCoordinates(pGame, 0x3002, MISSMODE_GetUnitX(pMissile), MISSMODE_GetUnitY(pMissile), pMissile, 124, 1, sub_00000001403A9130);
    return sub_0000000140399200(pGame, pMissile);
}
