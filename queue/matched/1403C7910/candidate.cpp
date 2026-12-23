// Actual SkillItem.cpp1246 EventFunc13_DamageToMana; source identity from exact skill-event table ordinal13.
#include "D2Assert.h"
struct Game;struct StatList;struct StatRecord;struct Record_1400F94C0;
struct Unit{int type;char gap4[0x84];StatList*stats;char gap90[0x12d];unsigned char version;};
struct Damage {char gap[0x134];int total;};
int STATLIST_UnitGetItemStatOrSkillStatValue(Unit*,int,unsigned short); // 0x140254600
int STATLIST_GetMaxManaFromUnit(Unit*); // 0x140256270
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int sub_0000000140250F10(StatList*,int,StatRecord*); // 0x140250F10
void STATLIST_SetUnitStat(Unit*,int,int,unsigned short); // 0x140254410
// iblis: differs The verified254410 definition uses unsigned short layer; older int declarations are wider opaque views of this physical slot.
void UNITS_SetOverlay(void*,int); // 0x140281300
// Complete real nullable StatsEx UnitGetStatValue body (current dataset adaptation); record tags share one physical object.
inline int Stat(Unit*u,int id,unsigned short layer){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto record=sub_00000001400F94C0(u->version,id);if(!record)return 0;return sub_0000000140250F10(list,(id<<16)+layer,reinterpret_cast<StatRecord*>(record));}
static __forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier)) / nDivisor;
}


// 0x1403C7910
int sub_00000001403C7910(Game*game,int event,Unit*attacker,Unit*target,Damage*damage,int skillId,int level){
 if(!attacker||attacker->type!=0)return 0;if(!damage)return 0;if(damage->total<=0)return 0;
 int value=STATLIST_UnitGetItemStatOrSkillStatValue(attacker,static_cast<unsigned>(skillId)>>16,static_cast<unsigned short>(skillId));if(value<=0)return 0;
 int maximum=STATLIST_GetMaxManaFromUnit(attacker);int mana=Stat(attacker,8,0);if(mana>=maximum)return 0;
 int updated=DATATBLS_ApplyRatio(damage->total,value,100)+mana;updated=updated>0?updated:0;
 // Non-original explicit assignment of the same final mana bound.
 if(updated<maximum)maximum=updated;
 STATLIST_SetUnitStat(attacker,8,maximum,0);
 // Retail canonical overlay entry has two physical formals; old unused flags argument absent in current verified declarations.
 UNITS_SetOverlay(attacker,152);return 1;
}
