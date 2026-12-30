
#include "D2Assert.h"
struct Unit;struct Path{char pad[0x70];Unit*target;};struct Stats{char pad[0x1c];int flags;char pad20[0xb10];unsigned bits[16];};
struct Unit{int type,classId;char pad8[0x30];Path*path;char pad40[0x48];Stats*stats;char pad90[0x12d];unsigned char version;};struct Game;
struct Monster{char pad[4];unsigned char aFlags[4];};struct Tables{char pad[0x298];int count;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
Monster* Mon(unsigned char,int); // 0x0000000140067150
// iblis: differs actual known linked monster-record flagbyte5 projection.
int Usable(Unit*,int); // 0x000000014024D2D0
// iblis: differs actual same Unit prefix projection of complete submitted CanConsume two-slot ABI.
void Validate(Game*,Unit*); // 0x000000014032D070
// iblis: differs full actual SUnit.cpp718 validation game/unit ABI; return ignored.
inline Unit* PathTarget(Path*p){if(!p)return nullptr;return p->target;}
inline Unit* Target(Game*g,Unit*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto path=u->path;if(!path)return nullptr;auto word=reinterpret_cast<unsigned long long>(path->target);return reinterpret_cast<Unit*>(word!=reinterpret_cast<unsigned long long>(u)?word:0);}
inline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->count;}
// Complete generic masked state-query source from exact29D380.
// non-original: literal bit representation of established gdwBitMasks values for fixed inlined state118; no added table reads.

inline int UNITS_GetUnitType(Unit* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->type;
}

inline int STATLIST_CheckState(Stats* pStatList, int nState)
{
    if (!pStatList)
        return 0;
    if (!(pStatList->flags & 0x80000000))
        return 0;
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStatList) + 0xAF0)[nState >> 5] & (1 << (nState & 31));
}

inline int Check(Unit* pUnit, int nState)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    default:
        return 0;
    case 0:
    case 1:
    case 3:
        break;
    }
    if (nState < 0 || nState >= Count(pUnit->version))
        return 0;
    if (!pUnit)
        return 0;
    return STATLIST_CheckState(pUnit->stats, nState);

}

// non-original DWORD mask-value boundary: compare the actual integer flag-query result as four bytes against zero (validated equivalent predicate).
__forceinline int MONSTERS_CheckMonStats2Flag(unsigned char nVersion, int nMonsterId, int nFlag)
{
    Monster* pRecord = Mon(nVersion, nMonsterId);
    if (!pRecord)
        return 0;
    return pRecord->aFlags[nFlag >> 3] & (1 << (nFlag & 7));
}
inline int UNITS_GetClassId(Unit* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->classId;
}
inline unsigned char UNITS_GetVersion(Unit* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->version;
}
inline int MONSTERS_IsSelectable(Unit* pUnit)
{
    if (UNITS_GetUnitType(pUnit) != 1)
        return 0;
    const int nClassId = UNITS_GetClassId(pUnit);
    const unsigned char nVersion = UNITS_GetVersion(pUnit);
    if (!MONSTERS_CheckMonStats2Flag(nVersion, nClassId, 12))
        return 0;
    return 1;
}
inline int Selectable(Unit* pUnit)
{
    if (!Usable(pUnit, 0))
        return 0;
    if (!MONSTERS_IsSelectable(pUnit))
        return 0;
    return 1;
}
// Full primary SkillBar287 plus actual generic State query, fresh source boundary after prior fixed-state-only attempts.
// 0x00000001404236F0
int SKILLS_SrvSt33_FindPotion_GrimWard(Game*g,Unit*u,int skill,int level){auto target=Target(g,u);if(!target)return 0;int result=Selectable(target);if(result&&Check(target,118))return 0;return result;}
