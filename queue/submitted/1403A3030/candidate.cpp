struct D2MissileDataStrc
{
    char pad00[0xC];
    short nSkillId, nSkillLevel;            // 0x0C
};
struct Unit
{
    int dwUnitType, dwClassId;
    unsigned int dwUnitId;
    int mode;
    D2MissileDataStrc* pMissileData;        // 0x10
    char pad18[0xD0];
    int nOwnerType, ownerId;               // 0xE8
    char padF0[0x38];
    unsigned int secondaryFlags;            // 0x128
};
struct Game { char pad00[0x106]; unsigned char nVersion; };
Unit* sub_000000014032BC80(Game* pGame, int nType, int nGUID);   // 0x000000014032BC80

inline int UNITS_GetUnitType(const Unit* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
#define CK !pUnit || pUnit->dwUnitType != 3

inline Unit* SUNIT_GetOwner(Game* pGame, Unit* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->ownerId);
}
inline int MISSILE_GetSkill(Unit* pUnit)
{
    if (CK || !pUnit->pMissileData)
        return 0;
    return pUnit->pMissileData->nSkillId;
}
inline int MISSILE_GetLevel(Unit* pUnit)
{
    if (CK)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkillLevel;
}

int sub_000000014032E720(void* pUnused, Unit* pOwner, Unit* pTarget);   // 0x000000014032E720
int Warcry(Game* pGame, Unit* pTarget, Unit* pOwner, int nSkillId, int nLevel);   // 0x0000000140423D60

// 0x00000001403A3030
int sub_00000001403A3030(Game* pGame, Unit* pMissile, Unit* pTarget)
{
    Unit* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
        return 1;
    // the first argument is never read and the link removed it, so its value here is not known
    if (pTarget && sub_000000014032E720(nullptr, pOwner, pTarget))
    {
        Warcry(pGame, pTarget, pOwner, MISSILE_GetSkill(pMissile), MISSILE_GetLevel(pMissile));
    }
    return 0;
}
