// Full true SkillSor Enchant + supported553650; current countDWORD/versionassert only; complete known gameplay API roles.
// 0x00000001404456E0  Source/D2Game/Skills/SkillSor.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo025_Enchant (1.14d, Source/D2Game/SKILLS/SkillSor.cpp) and D2MOO (MIT), after
// the verified D2R sibling 0x140552D00: gives the target (the caster when the target is not on its side) the skill's
// state for the aura length calc, with the six aura stats the skill's calcs give.
#include "D2Assert.h"

struct D2UnitStrc;struct Path{char gap[0x70];D2UnitStrc*target;};struct D2UnitStrc{int type;char gap4[0x34];Path*path;};
struct D2StatListStrc;

struct GamePrefix
{
    char _unk0x00[0x106];
    unsigned char version;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x74];
    union
    {
        short n74;                                   // +0x74
        short aAuraStatIds74[6];                     // +0x74  (wAuraStat[0..5] in Iblis-Codex)
    };
    unsigned int dwAuraLenCalc;                      // +0x80
    int dwAuraRangeCalc;                             // +0x84
    unsigned int dwAuraStatCalc[6];                  // +0x88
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

struct D2DataTables
{
    unsigned char gap[0x2D0];int stateCount;char gap2D4[0xFC4];
    int nItemStatCostTxtRecordCount;  // +0x1260
};

void* SKILLS_GetSkillsTxtRecord(unsigned char version, int nSkillId);   // 0x000000014006CD90


void Validate(GamePrefix*,D2UnitStrc*); // 0x0000000140378760
inline D2UnitStrc* SKILLS_GetTargetUnit(GamePrefix*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;auto target=p->target;if(target==u)return nullptr;return target;}
int SUNIT_AreUnitsAligned(GamePrefix* pGame, D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x0000000140379E10
int sub_00000001402C1610(unsigned char version, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001402C1610
D2StatListStrc* sub_00000001403AEF40(StateListParams*); // 0x00000001403AEF40
void STATLIST_SetStatValue(unsigned char, D2StatListStrc*, int, int, unsigned short); // 0x0000000140254220
// iblis: differs the callers pass the data set first (ecx is the byte), as the verified callers declare it (0x14051DE30)
void sub_000000014029D440(D2UnitStrc* pUnit, int nState);   // 0x000000014029D440

struct Slot{D2DataTables*tables;void*unused;};
extern Slot g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs canonical16Bslots/currentDWORDstatecount2D0/statcount1298.
inline D2DataTables* DATATBLS_GetDataTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
inline int sub_00000001402141A0(unsigned char v){return DATATBLS_GetDataTables(v)->stateCount;}
// Current complete submitted29D440 is unconditional SetGfxState(unit,state), not old toggle(unit,state,bool); actual call uses canonical two-formal setter with identical bit-setting semantics.
// 0x00000001404456E0
int SKILLS_SrvDo025_Enchant(GamePrefix* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = (const D2SkillsTxt*)SKILLS_GetSkillsTxtRecord(pGame->version, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    if (pSkillsTxtRecord->n74 < -1 || pSkillsTxtRecord->n74 >= DATATBLS_GetDataTables(pGame->version)->nItemStatCostTxtRecordCount)
    {
        return 0;
    }

    if (pSkillsTxtRecord->nAuraSourceState < 0 || pSkillsTxtRecord->nAuraSourceState >= sub_00000001402141A0(pGame->version))
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (pTarget && !SUNIT_AreUnitsAligned(pGame, pUnit, pTarget))
    {
        pTarget = pUnit;
    }

    if (!pTarget)
    {
        pTarget = pUnit;
    }

    StateListParams tParams;
    tParams.nFlags = 0;
    tParams.pCallback = nullptr;
    tParams.pCaster = pUnit;
    tParams.pTarget = pTarget;
    tParams.nSkillId = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nDuration = sub_00000001402C1610(pGame->version, pUnit, pSkillsTxtRecord->dwAuraLenCalc, nSkillId, nSkillLevel);
    tParams.nExpireFrame = -1;
    tParams.nState = pSkillsTxtRecord->nAuraSourceState;
    D2StatListStrc* pStatList = sub_00000001403AEF40(&tParams);
    if (!pStatList)
    {
        return 0;
    }

    for (int i = 0; i < 6; ++i)
    {
        if (pSkillsTxtRecord->aAuraStatIds74[i] >= 0 && pSkillsTxtRecord->aAuraStatIds74[i] < DATATBLS_GetDataTables(pGame->version)->nItemStatCostTxtRecordCount)
        {
            const int nValue = sub_00000001402C1610(pGame->version, pUnit, pSkillsTxtRecord->dwAuraStatCalc[i], nSkillId, nSkillLevel);
            if (nValue)
            {
                STATLIST_SetStatValue(pGame->version, pStatList, pSkillsTxtRecord->aAuraStatIds74[i], nValue, 0);
            }
        }
    }

    sub_000000014029D440(pTarget, pSkillsTxtRecord->nAuraSourceState);
    return 1;
}
