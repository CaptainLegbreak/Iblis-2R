// 0x000000014055C080  Source/D2Game/Skills/SkillNec.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo056_Golem (1.14d, Source/D2Game/SKILLS/SkillNec.cpp) and D2MOO (MIT), after the
// verified D2R summon ShadowWarrior_Master (0x1405710C0): summons the skill's golem with its stats. D2R asserts the
// summon, pet type and summon mode, and a golem whose skill raises it from a corpse takes the targeted monster's place
// (the monster is removed and freed).
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2ClientStrc;
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x26];
    unsigned char nFlags26;                          // +0x26
    unsigned char nFlags27;                          // +0x27
    char _unk0x28[0xE8];
    short wSummon;                                   // +0x110
    char nPetType;                                   // +0x112
    unsigned char nSumMode;                          // +0x113
    unsigned int dwPetMax;                           // +0x114
};

struct D2DataTables
{
    char _unk0x00[0xF60];
    unsigned long long nMonStatsTxtRecordCount;      // +0xF60
};

struct D2SummonArgStrc
{
    unsigned int dwFlags;                            // +0x00
    unsigned int nUnk04;                             // +0x04
    D2UnitStrc* pOwner;                              // +0x08
    short nHcIdx;                                    // +0x10
    short nUnk12;                                    // +0x12
    int nAiSpecialState;                             // +0x14
    int nMonMode;                                    // +0x18
    int nX;                                          // +0x1C
    int nY;                                          // +0x20
    int nPetType;                                    // +0x24
    int nPetMax;                                     // +0x28
    int nUnk2C;                                      // +0x2C
};

extern const unsigned int gdwBitMasks[32];   // 0x0000000141D996D0

void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
bool sub_0000000140438E60(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId);   // 0x0000000140438E60
int sub_000000014048E460(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014048E460
int sub_00000001403501E0(D2UnitStrc* pUnit);   // 0x00000001403501E0
int sub_000000014033A9A0(D2UnitStrc*, int);   // 0x000000014033A9A0
int sub_00000001402B4420(int nDataSet);   // 0x00000001402B4420
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
D2UnitStrc* sub_00000001404350E0(D2GameStrc* pGame, D2SummonArgStrc* pArgs);   // 0x00000001404350E0
int GetUnitCastId(D2UnitStrc* pUnit);   // 0x000000014034B6C0
void sub_000000014055B040(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPet, int nSkillId, int nSkillLevel, int nCastId);   // 0x000000014055B040
void sub_00000001404996B0(D2GameStrc* pGame, D2UnitStrc* pPet, D2UnitStrc* pCorpse);   // 0x00000001404996B0
void sub_00000001404371E0(D2UnitStrc*);   // 0x00000001404371E0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void sub_00000001402EF4D0(D2ActiveRoomStrc* pRoom, int nUnitType, int nUnitId);   // 0x00000001402EF4D0
void sub_000000014048FAA0_RemoveAndFreeUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FAA0
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_0000000140480AD0(D2ClientStrc* pClient, D2UnitStrc* pPet);   // 0x0000000140480AD0
int sub_000000014034B8B0(D2UnitStrc* pUnit);   // 0x000000014034B8B0
void sub_000000014058D950(D2GameStrc* pGame, D2UnitStrc* pPet, int nArg, int nNodeIndex);   // 0x000000014058D950

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x000000014055C080
int SKILLS_SrvDo056_Golem(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    UNITS_SetUnitFlag40(pUnit, 1);

    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!nSkillId)
    {
        return 0;
    }

#line 1901 "D2Game\\src\\Skills\\SkillNec.cpp"
    D2_ASSERT(pSkillsTxtRecord->wSummon >= 0 && pSkillsTxtRecord->wSummon < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nMonStatsTxtRecordCount));
    if (pSkillsTxtRecord->wSummon < 0 || pSkillsTxtRecord->wSummon >= NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nMonStatsTxtRecordCount))
    {
        return 0;
    }

    bool bFromCorpse;
    D2UnitStrc* pTarget;
    if ((pSkillsTxtRecord->nFlags26 & static_cast<unsigned char>(gdwBitMasks[4])) && (pSkillsTxtRecord->nFlags27 & static_cast<unsigned char>(gdwBitMasks[0])))
    {
        bFromCorpse = true;
        pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
        if (!pTarget || UNITS_GetUnitType(pTarget) != 1 || !sub_0000000140438E60(pGame, pUnit, nSkillId)
            || !sub_000000014048E460(pGame, pUnit, pTarget) || !sub_00000001403501E0(pTarget) || !sub_000000014033A9A0(pTarget, 1))
        {
            return 0;
        }
    }
    else
    {
        bFromCorpse = false;
        pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    }

    unsigned char nPetType = pSkillsTxtRecord->nPetType;
#line 1933 "D2Game\\src\\Skills\\SkillNec.cpp"
    D2_ASSERT(pSkillsTxtRecord->nPetType >= 0 && pSkillsTxtRecord->nPetType < sub_00000001402B4420(pGame->nDataSet));
    if (nPetType >= sub_00000001402B4420(pGame->nDataSet))
    {
        nPetType = 0;
    }

    unsigned char nSumMode = pSkillsTxtRecord->nSumMode;
#line 1939 "D2Game\\src\\Skills\\SkillNec.cpp"
    D2_ASSERT(nSumMode < 16);
    if (nSumMode >= 16)
    {
        nSumMode = 1;
    }

    D2SummonArgStrc summonArg = {};
    summonArg.dwFlags = 0;
    summonArg.pOwner = pUnit;
    summonArg.nHcIdx = pSkillsTxtRecord->wSummon;
    summonArg.nAiSpecialState = 0;
    summonArg.nMonMode = nSumMode;
    summonArg.nPetType = nPetType;
    summonArg.nPetMax = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwPetMax, nSkillId, nSkillLevel);

    D2UnitStrc* pPet = sub_00000001404350E0(pGame, &summonArg);
    if (!pPet)
    {
        return 0;
    }

    sub_000000014055B040(pGame, pUnit, pPet, nSkillId, nSkillLevel, GetUnitCastId(pUnit));
    if (bFromCorpse)
    {
        sub_00000001404996B0(pGame, pPet, pTarget);
        if (UNITS_GetUnitType(pTarget) == 1)
        {
            sub_00000001404371E0(pTarget);
        }

#line 1972 "D2Game\\src\\Skills\\SkillNec.cpp"
        const int nUnitId = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
        const int nUnitType = UNITS_GetUnitType(pTarget);
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pTarget);
        sub_00000001402EF4D0(pRoom, nUnitType, nUnitId);
        sub_000000014048FAA0_RemoveAndFreeUnit(pGame, pTarget);
    }

    sub_0000000140480AD0(SUNIT_GetClientFromPlayer(pUnit), pPet);
    sub_000000014058D950(pGame, pPet, 0, sub_000000014034B8B0(pUnit));
    return 1;
}
