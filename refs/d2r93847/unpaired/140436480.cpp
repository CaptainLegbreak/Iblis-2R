// 0x0000000140436480  Source/D2Game/Skills/Skills.cpp
// Adapted from Iblis-Codex SKILLS_StartUsedSkill and SKILLS_CheckUsedSkillTarget (1.14d, Source/D2Game/SKILLS/
// Skills.cpp) and D2MOO (MIT): starts the unit's used skill once its target, its charges and the town rule allow it;
// a player that cannot is returned to town-neutral. D2R also records on the player when the skill started.
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2ClientStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2SkillStrc;

struct D2SkillsTxt
{
    char _unk0x00[0x25];
    unsigned char nFlags25;                          // +0x25
    unsigned char nFlags26;                          // +0x26
    unsigned char nFlags27;                          // +0x27
    char _unk0x28[0x2A8];
    unsigned char nItemTypeLevel;                    // +0x2D0
};

struct D2PlayerDataStrc
{
    char _unk0x000[0x204];
    int nSkillStartClientValue;                      // +0x204
    char _unk0x208[0x4];
    int nSkillStartFrame;                            // +0x20C
};

extern const unsigned int gdwBitMasks[32];   // 0x0000000141D996D0

D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int sub_000000014033E080(D2SkillStrc* skill, const char* szFile, int nLine);   // 0x000000014033E080
// iblis: differs this caller passes the file and line the getter ignores
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_000000014048E460(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014048E460
int sub_000000014048E3A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId);   // 0x000000014048E3A0
int sub_000000014048E250(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId);   // 0x000000014048E250
int UNITS_GetUnitFlag02(const D2UnitStrc* pUnit);   // 0x00000001403500E0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void UNITS_SetTargetUnit(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014034E0C0
int sub_000000014033D1E0_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nValue, int nUnused);   // 0x000000014033D1E0
// iblis: differs this caller passes the flag as a full int (lea r8d, [r9 + 1])
int SKILLS_GetSkillInfo(const D2SkillStrc* pSkill, int* pOwnerGUID, int* pSkillId, int* pSkillLevel, int* pCharges);   // 0x000000014033CAA0
void sub_000000014033E920(D2UnitStrc* pUnit);   // 0x000000014033E920
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750
void sub_000000014034F430(D2UnitStrc* pUnit, D2SkillStrc* pSkill, unsigned long long nValue);   // 0x000000014034F430
// iblis: differs the value is passed as 0xFFFFFFFF in a full register (mov r8d, -1 with rdx known zero)
void sub_000000014042D2C0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nMode, int nArg5, int nArg6, int nArg7, int nArg8);   // 0x000000014042D2C0
int sub_000000014043B3E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bForce);   // 0x000000014043B3E0
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
int sub_0000000140484F40(D2ClientStrc* pClient);   // 0x0000000140484F40

static __forceinline int SKILLS_CheckUsedSkillTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId)
{
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 1;
    }

    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    if ((pSkillsTxtRecord->nFlags26 & static_cast<unsigned char>(gdwBitMasks[4]))
        && !sub_000000014048E460(pGame, pUnit, pTarget) && !sub_000000014048E3A0(pGame, pUnit, pTarget, nSkillId) && !sub_000000014048E250(pGame, pUnit, pTarget, nSkillId))
    {
        return 0;
    }

    if (UNITS_GetUnitFlag02(pTarget))
    {
        if (UNITS_GetUnitType(pTarget) == 1 && UNITS_GetUnitMode(pTarget) == 12)
        {
            if (pSkillsTxtRecord->nFlags27 & static_cast<unsigned char>(gdwBitMasks[0]))
            {
                return 1;
            }
        }
        else if (!(pSkillsTxtRecord->nFlags27 & static_cast<unsigned char>(gdwBitMasks[0])))
        {
            return 1;
        }
    }

    UNITS_SetTargetUnit(pUnit, nullptr);
    return 1;
}

// 0x0000000140436480
int sub_0000000140436480(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    const int nSkillId = sub_000000014033E080(pSkill, "D2Game\\src\\Skills\\Skills.cpp", 3399);
    if (SKILLS_CheckUsedSkillTarget(pGame, pUnit, nSkillId))
    {
        int nOwnerGUID;
        int nInfoSkillId;
        int nSkillLevel = sub_000000014033D1E0_GetSkillLevel(pUnit, pSkill, 1, 0);
        int nCharges;
        if (SKILLS_GetSkillInfo(pSkill, &nOwnerGUID, &nInfoSkillId, &nSkillLevel, &nCharges) && !nCharges)
        {
            return 0;
        }

        const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
        if (!pSkillsTxtRecord)
        {
            return 0;
        }

        if (pSkillsTxtRecord->nItemTypeLevel == 3)
        {
            sub_000000014033E920(pUnit);
        }

        D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
        if (pTarget && !(pSkillsTxtRecord->nFlags27 & static_cast<unsigned char>(gdwBitMasks[2])) && sub_000000014048E250(pGame, pUnit, pTarget, nSkillId))
        {
            return 0;
        }

        if ((pSkillsTxtRecord->nFlags25 & static_cast<unsigned char>(gdwBitMasks[0])) || !DUNGEON_IsRoomInTown(UNITS_GetRoom(pUnit)))
        {
            const int nResult = sub_000000014043B3E0(pGame, pUnit, nSkillId, nSkillLevel, 0);
            if (UNITS_GetUnitType(pUnit) == 0)
            {
                if (nResult)
                {
                    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pUnit);
                    D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pUnit);
                    pPlayerData->nSkillStartClientValue = pClient ? sub_0000000140484F40(pClient) : 0;
                    pPlayerData->nSkillStartFrame = pGame->dwGameFrame;
                }
                else
                {
                    sub_000000014042D2C0(pGame, pUnit, nullptr, 5, 0, 0, 1, 0);
                }
            }

            return nResult;
        }

        sub_000000014034F430(pUnit, nullptr, 0xFFFFFFFF);
    }

    if (UNITS_GetUnitType(pUnit) == 0)
    {
        sub_000000014042D2C0(pGame, pUnit, nullptr, 5, 0, 0, 1, 0);
    }

    return 0;
}
