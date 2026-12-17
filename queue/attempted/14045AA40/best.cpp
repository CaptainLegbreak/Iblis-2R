// Non-original partial resistance-stat and monster-record views.
struct Stats;struct Unit{int type,index;char pad[0x80];Stats* stats;char pad90[0x12d];unsigned char version;};struct Record_1400F94C0{char aData[0x144];};struct MonsterRecord{char p[0xc];int exempt;};
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int sub_0000000140250EA0(Stats*,int,Record_1400F94C0*); // 0x0000000140250EA0
MonsterRecord* sub_00000001402B5C00(unsigned char,int,int); // 0x00000001402B5C00
// Actual byte-verified Iblis-Codex SkillNec.cpp005C3540 uses breaks to a common final return, unlike the D2MOO early-return form.
// Actual D2MOO SkillNec.cpp SKILLS_ApplyResistanceImmunityPenalty, with real cross-file hireling/base-stat accessors inlined.
inline int Hireling(Unit* unit){if(!unit||unit->type!=1)return 0;auto row=sub_00000001402B5C00(unit->version,unit->version!=1,unit->index);if(row)return row->exempt;return 0;}
inline int BaseStat(Unit* unit,int stat){if(!unit)return 0;auto row=sub_00000001400F94C0(unit->version,stat);if(!row)return 0;if(!unit->stats)return 0;return sub_0000000140250EA0(unit->stats,stat<<16,row);}
// 0x000000014045AA40
int sub_000000014045AA40(void*,Unit* unit,int stat,int value){switch(stat){case 36:case 37:case 39:case 41:case 43:case 45:if(value>0||(unit&&unit->type==0)||Hireling(unit)||BaseStat(unit,stat)<100)break;return value/5;default:break;}return value;}
