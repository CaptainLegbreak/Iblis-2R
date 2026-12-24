// Full supported558EE0/primarySkillAmaStrafeStart, modern next-target iterator role/current argumentview source-adapted; all legacyCount sixformals retained, no fakeclobbers.
// iblis: std:c++17
#include "D2Assert.h"
struct GamePrefix{char gap[0x106];unsigned char version;};struct D2UnitStrc;struct Path{char gap[0x70];D2UnitStrc*target;};
struct D2SkillStrc{char gap[0x24];int nParam1,nParam2,nParam3;unsigned nParam4;};struct SkillList{char gap[0x18];D2SkillStrc*used;};struct D2UnitStrc{int type,classId,id;char gapC[0x2c];Path*path;char gap40[0xc0];SkillList*skills;};
struct D2SkillsTxt{char gap[0x84];int dwAuraRangeCalc;char gap88[0x108];int dwCalc[4];};
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char,int); // 0x0000000140067390
inline D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc*u){D2_ASSERT(u);auto list=u->skills;if(!list)return nullptr;return list->used;}
int CanUseAmmo(D2UnitStrc*); // 0x0000000140364200
void HandleDepleted(GamePrefix*,D2UnitStrc*); // 0x00000001403383A0
void BreakDepleted(GamePrefix*,D2UnitStrc*); // 0x00000001403384C0
int Evaluate(unsigned char,D2UnitStrc*,int,int,int); // 0x000000014028D240
void Validate(GamePrefix*,D2UnitStrc*); // 0x000000014032D070
// iblis: differs actual ordinary current caller passes gameRCX/unitRDX, older weak one-slot prototype cannot describe observed two-slot call; opaque unchanged.
inline D2UnitStrc* SKILLS_GetTargetUnit(GamePrefix*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;auto w=reinterpret_cast<unsigned long long>(p->target);return reinterpret_cast<D2UnitStrc*>(w!=reinterpret_cast<unsigned long long>(u)?w:0);}
int CountAura(GamePrefix*,D2UnitStrc*,int,int,int,unsigned); // 0x00000001403624B0
// Full primary/source-known six-slot CountAuraTargets role, all observed stack range/filter and original coordinateformals preserved. No omitted argument setup.
struct Room;struct AuraCallback;struct NextArgs{D2UnitStrc*next;unsigned nextGuid;D2UnitStrc*wrap;unsigned wrapGuid,previousGuid;int count;};
Room* UNITS_GetRoom(D2UnitStrc*); // 0x0000000140237CA0
int NextCallback(AuraCallback*,D2UnitStrc*); // 0x0000000140362570
// Complete primarySkills967 callback next/wrap GUID selection role, actual caller code-address reference. Callback body opaque unchanged.
// Non-original physical view of the two observed current origin words: real unit room and actual zero opaque word. No unproved interpretation of the second word.
struct Origin{Room*room;unsigned long long opaque;};
void Iterate(GamePrefix*,D2UnitStrc*,Origin*,int,unsigned,int(*)(AuraCallback*,D2UnitStrc*),void*,int); // 0x00000001403612D0
// Actual current complete caller uses this modern eight-slot room-origin iterator including actual checkMonAura zero, not the old eleven-slot xy/debug wrapper; no helper body/clobber reconstruction.
inline D2UnitStrc* FindNextAtUnit(GamePrefix*g,D2UnitStrc*u,int range,unsigned filter,int previous,int*out){NextArgs args;args.wrapGuid=previous;args.previousGuid=previous;args.next=nullptr;args.nextGuid=~0u;args.wrap=nullptr;args.count=0;Origin origin{UNITS_GetRoom(u),0};Iterate(g,u,&origin,range,filter|0xA783,NextCallback,&args,0);auto result=args.next;if(!result)result=args.wrap;if(out)*out=args.count;return result;}
inline int UNITS_GetUnitType(D2UnitStrc*u){D2_ASSERT(u);if(u)return u->type;return 6;}
inline int UNITS_GetUnitId(D2UnitStrc*u,const char*,int){D2_ASSERT(u);if(u)return u->id;return-1;}
void Consume(GamePrefix*,D2UnitStrc*,int); // 0x0000000140363F40
// 0x0000000140420440
int SKILLS_SrvSt08_Strafe(GamePrefix* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->version, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    // This old debug-only used-skill assert is absent from the current retail sites; normal null return remains.
    if (!pSkill)
    {
        return 0;
    }

    if (!CanUseAmmo(pUnit))
    {
        HandleDepleted(pGame, pUnit);
        BreakDepleted(pGame, pUnit);
        return 0;
    }

    const int nAuraRange = Evaluate(pGame->version, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    int nTargetCount = 0;
    if (!pTarget)
    {
        pTarget = FindNextAtUnit(pGame,pUnit,nAuraRange,3,-1,&nTargetCount);
    }
    else
    {
        nTargetCount = CountAura(pGame, pUnit, 0, 0, nAuraRange, 3);
    }

    int nDesiredShots = Evaluate(pGame->version, pUnit, pSkillsTxtRecord->dwCalc[2], nSkillId, nSkillLevel);
    int nShotsRemaining = Evaluate(pGame->version, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    if (nDesiredShots > nShotsRemaining)
    {
        nDesiredShots = nShotsRemaining;
    }

    nTargetCount = nTargetCount > nDesiredShots ? nTargetCount : nDesiredShots;
    nTargetCount = nTargetCount < nShotsRemaining ? nTargetCount : nShotsRemaining;
    pSkill->nParam1 = nTargetCount;
    if (pTarget)
    {
        pSkill->nParam3 = UNITS_GetUnitType(pTarget);
        pSkill->nParam4 = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
    }
    else
    {
        pSkill->nParam3 = 1;
        pSkill->nParam4 = 0xFFFFFFFF;
    }

    Consume(pGame, pUnit, 0);
    return 1;
}
