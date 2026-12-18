// 0x0000000140571CE0  Source/D2Game/Skills/SkillAss.cpp
// D2R-only server start function 70 (skills.txt srvstfunc), used by Health Link: with the skill on the unit and a
// positive 0x140571700 variant, the unit gets the skill's state (+0xA0) for the +0x80 calc's duration through
// 0x140433D20 (StateListParams as in the verified 0x14051DE30), with the skill, level and cast id stats.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;
struct D2SkillStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x80];
    int dwAuraLenCalc;                               // +0x80
    char _unk0x84[0x1C];
    short nAuraSourceState;                          // +0xA0
};

struct StateListParams
{
    D2UnitStrc* pCaster;
    D2UnitStrc* pTarget;
    int nSkillId;
    int nSkillLevel;
    int nDuration;
    int nExpireFrame;
    int nFlags;
    int nState;
    void* pCallback;
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
D2SkillStrc* sub_000000014033DD40(D2UnitStrc*, int, int);   // 0x000000014033DD40
int sub_0000000140571700(D2UnitStrc* pUnit, int nSkillId);   // 0x0000000140571700
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5160
int sub_00000001402141A0(unsigned char nDataSet);   // 0x00000001402141A0
void sub_00000001404370B0(D2UnitStrc* pUnit, int nState, int nParam);   // 0x00000001404370B0
D2StatListStrc* sub_0000000140433D20(StateListParams*); // 0x0000000140433D20
void sub_0000000140574480(D2UnitStrc*, D2StatListStrc*, const D2SkillsTxt*, int, int);   // 0x0000000140574480
void STATLIST_SetStatIfListIsValid(unsigned char, D2StatListStrc*, int, int, unsigned short); // 0x00000001402F7C00
// iblis: differs the callers pass the data set first (ecx is the byte), as the verified callers declare it (0x14051DE30)
int GetUnitCastId(D2UnitStrc* pUnit);   // 0x000000014034B6C0
int sub_0000000140435920(unsigned char, D2StatListStrc*, int);   // 0x0000000140435920
void sub_00000001403355A0(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403355A0

// 0x0000000140571CE0
int sub_0000000140571CE0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord || !sub_000000014033DD40(pUnit, nSkillId, 0) || sub_0000000140571700(pUnit, nSkillId) <= 0)
    {
        return 0;
    }

    const int nDuration = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraLenCalc, nSkillId, nSkillLevel);
#line 2995 "D2Game\\src\\Skills\\SkillAss.cpp"
    D2_ASSERT(nDuration > 0);
    if (nDuration <= 0)
    {
        return 0;
    }

#line 3001 "D2Game\\src\\Skills\\SkillAss.cpp"
    D2_ASSERT(pSkillsTxtRecord->nAuraSourceState >= 0 && pSkillsTxtRecord->nAuraSourceState < sub_00000001402141A0(pGame->nDataSet));
    if (pSkillsTxtRecord->nAuraSourceState < 0 || pSkillsTxtRecord->nAuraSourceState >= sub_00000001402141A0(pGame->nDataSet))
    {
        return 0;
    }

    sub_00000001404370B0(pUnit, pSkillsTxtRecord->nAuraSourceState, 0);

    StateListParams tParams;
    tParams.nFlags = 0;
    tParams.pCallback = nullptr;
    tParams.pCaster = pUnit;
    tParams.pTarget = pUnit;
    tParams.nSkillId = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nDuration = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraLenCalc, nSkillId, nSkillLevel);
    tParams.nExpireFrame = -1;
    tParams.nState = pSkillsTxtRecord->nAuraSourceState;
    D2StatListStrc* pStatList = sub_0000000140433D20(&tParams);
    if (!pStatList)
    {
        return 0;
    }

    sub_0000000140574480(pUnit, pStatList, pSkillsTxtRecord, nSkillId, nSkillLevel);
    STATLIST_SetStatIfListIsValid(pGame->nDataSet, pStatList, 0x15E, nSkillId, 0);
    STATLIST_SetStatIfListIsValid(pGame->nDataSet, pStatList, 0x15F, nSkillLevel, 0);
    STATLIST_SetStatIfListIsValid(pGame->nDataSet, pStatList, 0xCA, sub_0000000140435920(pGame->nDataSet, pStatList, GetUnitCastId(pUnit)), 0);
    sub_00000001403355A0(pUnit, pSkillsTxtRecord->nAuraSourceState, 1);
    return 1;
}
