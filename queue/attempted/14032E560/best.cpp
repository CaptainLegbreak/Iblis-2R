// Returns 1 when a skill with the flag bit 0x02 at 0x27 is used by a player on itself or on a monster that player
// owns; the caster must be a player unless the target is a monster.
struct Game_14032E560
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct SkillRecord_14032E560
{
    char unk0x00[0x27];
    unsigned char nFlags;                   // 0x27
};

struct UnitGuid_14032E560
{
    int nId;
    int nType;
};

struct Owner_14032E560
{
    char unk0x00[0x60];
    void* pOwner;                           // 0x60
    UnitGuid_14032E560 tOwnerGuid;          // 0x68
};

struct MonsterData_14032E560
{
    char unk0x00[0x38];
    Owner_14032E560* pOwnerInfo;            // 0x38
};

struct Unit_14032E560
{
    int nType;                              // 0x00
    int nClassId;                           // 0x04
    int nId;                                // 0x08
    int nMode;                              // 0x0C
    MonsterData_14032E560* pMonsterData;    // 0x10
};

inline int GetOwnerId_14032E560(Unit_14032E560* pUnit, int* pType)
{
    if (pUnit->nType != 1)
        return -1;
    Owner_14032E560* pInfo = (Owner_14032E560*)pUnit->pMonsterData;
    if (pInfo)
        pInfo = pUnit->pMonsterData->pOwnerInfo;
    if (!pInfo->pOwner)
        return -1;
    const int nId = pInfo->tOwnerGuid.nId;
    *pType = pInfo->tOwnerGuid.nType;
    return nId;
}

void* sub_0000000140067390(unsigned char nVersion, int nValue);   // 0x0000000140067390

// 0x000000014032E560
int sub_000000014032E560(Game_14032E560* pGame, Unit_14032E560* pCaster, Unit_14032E560* pTarget, int nSkillId)
{
    if (!pCaster || !pTarget)
        return 0;
    if (pCaster->nType != 0 && pTarget->nType != 1)
        return 0;
    SkillRecord_14032E560* pSkill = (SkillRecord_14032E560*)sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkill || !(pSkill->nFlags & 2))
        return 0;
    int nOwnerType;
    int nOwnerId = GetOwnerId_14032E560(pTarget, &nOwnerType);
    if (nOwnerType == 0 && nOwnerId == pCaster->nId)
        return 1;
    return 0;
}
