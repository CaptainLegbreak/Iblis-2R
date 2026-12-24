// Non-original partial resistance-stat and monster-record views.
struct StatList;struct StatRecord;struct Record_14026DE80;struct Stats;struct Unit{int type,index;char pad[0x80];Stats* stats;char pad90[0x12d];unsigned char version;};struct Record_1400DD5D0{char aData[0x144];};struct MonsterRecord{char p[0xc];int exempt;};
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int sub_000000014020BB00(StatList*,int,StatRecord*); // 0x000000014020BB00
Record_14026DE80* sub_000000014026DE80(unsigned char,int,int); // 0x000000014026DE80
// Actual byte-verified Iblis-Codex SkillNec.cpp005C3540 uses breaks to a common final return, unlike the D2MOO early-return form.
// Actual D2MOO SkillNec.cpp SKILLS_ApplyResistanceImmunityPenalty, with real cross-file hireling/base-stat accessors inlined.
inline int Hireling(Unit* unit){if(!unit||unit->type!=1)return 0;auto row=(MonsterRecord*)sub_000000014026DE80(unit->version,unit->version!=1,unit->index);if(row)return row->exempt;return 0;}
inline int BaseStat(Unit* unit,int stat){if(!unit)return 0;auto row=sub_00000001400DD5D0(unit->version,stat);if(!row)return 0;if(!unit->stats)return 0;return sub_000000014020BB00((StatList*)unit->stats,stat<<16,(StatRecord*)row);}
// The parameter is a small class of its own: that decides which register it is kept in.
struct Unit_14040F240
{
    Unit* unit;
    Unit_14040F240(Unit* unitIn) : unit(unitIn) {}
};
struct Stat_14040F240
{
    int stat;
    Stat_14040F240(int statIn) : stat(statIn) {}
};

// 0x000000014040F240
int sub_000000014040F240(void*,Unit_14040F240 tUnit,Stat_14040F240 tStat,int value){switch(tStat.stat){case 36:case 37:case 39:case 41:case 43:case 45:if(value>0||(tUnit.unit&&tUnit.unit->type==0)||Hireling(tUnit.unit)||BaseStat(tUnit.unit,tStat.stat)<100)break;return value/5;default:break;}return value;}
