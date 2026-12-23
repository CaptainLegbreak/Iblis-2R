#include "D2Assert.h"
struct StatRecord;
struct StatList { char pad00[0x20]; int nState; float flExpireFrame; char pad28[0x40]; StatList* pNext; };
struct StatListEx { char pad00[0x1c]; int nFlags; char pad20[0xb0]; StatList* pFirst; StatList* pLast; };
struct Game { char pad00[0x170]; int nFrame; };
struct Unit { char pad00[0x88]; StatListEx* pStatList; char pad90[0x48]; Game* pGame; char padE0[0xdd]; unsigned char nVersion; };
StatRecord* sub_00000001400F94C0(unsigned char, int); // 0x1400F94C0
int GetTotal(StatList*, int, StatRecord*); // 0x140250F10
int BaseStat(StatList*, int, StatRecord*); // 0x140250EA0
int STATLIST_GetMaxLifeFromUnit(Unit*); // 0x140256210

inline int GetLife(Unit* pUnit)
{
    if (!pUnit)
        return 0;
    StatListEx* pStats = pUnit->pStatList;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nVersion, 6);
    if (!pRecord)
        return 0;
    return GetTotal((StatList*)pStats, 6 << 16, pRecord);
}
inline StatList* FindState(StatListEx* ex,int state){
 for(auto p=ex->pFirst;p;p=p->pNext)if(p->nState==state)return p;
 for(auto p=ex->pLast;p;p=p->pNext)if(p->nState==state)return p;
 return nullptr;
}
inline StatList* UnitState(Unit* p,int state){D2_ASSERT(p);if(p->pStatList&&p->pStatList->nFlags<0)return FindState(p->pStatList,state);return nullptr;}
inline int GetListStat(Unit* pUnit, StatList* pList, int nStat)
{
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return BaseStat(pList, nStat << 16, pRecord);
}

// The percentage of its life the unit will have left when state 100 (its life drain) runs out, or 0 without the state.
// 0x000000014033BD50
unsigned char sub_000000014033BD50(Unit* pUnit)
{
    int nLife = GetLife(pUnit);
    int nMaxLife = STATLIST_GetMaxLifeFromUnit(pUnit) >> 8;
    StatList* pState = UnitState(pUnit, 100);
    if (!pState || !nMaxLife)
        return 0;
    int nFrames = (int)pState->flExpireFrame - pUnit->pGame->nFrame;
    int nPercent = 100 * ((nLife + GetListStat(pUnit, pState, 74) * nFrames) >> 8) / nMaxLife;
    return nPercent > 100 ? 100 : (unsigned char)nPercent;
}
