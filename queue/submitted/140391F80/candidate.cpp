#include "D2Assert.h"
// Complete primary ObjMode1541..1576 shrine health/mana; source-anchored24tableD800. Current dispatch datasetbyte first is retained even unused.
struct StatList;struct StatRecord;struct SkillRecord{unsigned short id;char gap2[0x23e];int toHit;char tail[0xa8];};struct Skill{SkillRecord*record;Skill*next;char gap10[0x3c];int owner;};struct Skills{Skill*first;};struct Unit{int type,classId;char gap8[0x80];StatList*stats;char gap90[0x70];Skills*skills;char gap108[0xb5];unsigned char tableIndex;};struct Op{void*game;Unit*object;Unit*player;};struct ShrineRecord;
StatRecord* GetRecord(unsigned char,int); // 0x00000001400DD5D0
// iblis: differs same opaque ItemStatCost144B record pointer.
int GetTotal(StatList*,int,StatRecord*); // 0x000000014020BB70
int STATLIST_GetMaxLifeFromUnit(Unit*); // 0x000000014020FA50
int STATLIST_GetMaxManaFromUnit(Unit*); // 0x000000014020FAB0
void STATLIST_AddStat(unsigned char,StatList*,int,int,unsigned short); // 0x000000014020E2F0
char* Events(); // 0x0000000140244490
// iblis: differs the same record under this unit's own type name
struct StatIncrease{Unit*unit;int stat,delta;};
void Notify(char*,const StatIncrease*); // 0x000000014006E4A0
// iblis: differs same 16B source-known positive-stat event as exact254410; canonical bool* refers to other payloads.
inline int Value(Unit*u,int stat,unsigned short layer){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto record=GetRecord(u->tableIndex,stat);if(!record)return 0;return GetTotal(list,(stat<<16)+layer,record);}
// Modern StatIncrease notification independently established by exact254410 + current wrappers; opaque event runtime remains unmodified.
inline void AddUnit(Unit*u,int stat,int delta,unsigned short layer){if(delta){D2_ASSERT(u);STATLIST_AddStat(u->tableIndex,u->stats,stat,delta,layer);if(delta>0){StatIncrease event={u,stat,delta};Notify(Events()+0x5c8,&event);}}}

// Full supported unpaired594DA0 proves actual FIVE inputs incl ignored intsecond; primaryObjMode3860+ToHit3827.
struct Inventory;Inventory* InventoryOf(Unit*); // 0x0000000140236970
// iblis: differs same source-proven real typed Inventory pointer getter as canonical.
Unit* LeftWeapon(Inventory*); // 0x000000014023FBB0
int AttackRate(Unit*); // 0x000000014023B040
int ItemType(Unit*); // 0x0000000140227820
int SKILLS_GetWeaponMasteryBonus(Unit*,Unit*,Skill*,int); // 0x000000014024D610
// iblis: differs the same record under this unit's own type name
int STATLIST_UnitGetItemStatOrSkillStatValue(Unit*,int,unsigned short); // 0x000000014020E7C0
// iblis: differs same actual UnitGetItemStatOrSkillValue prefix, no physical ABIchange.
struct CharRecord{char gap[0x38];int toHit;char tail[0x98];};
CharRecord* CharStats(unsigned char,int); // 0x000000014006E750
// iblis: differs equivalent actualD4 CharStats record prefix.
void* PLAYER_GetWeaponForSkill(void*); // 0x000000014023B720
// iblis: differs the same record under this unit's own type name
int MonsterSecondary(Unit*); // 0x000000014023D330
// iblis: differs the same record under this unit's own type name
int Wield(Unit*,Inventory*,unsigned char); // 0x0000000140241B30
inline bool ExcludesSecondary(Unit*u){return u&&u->type==1&&MonsterSecondary(u)!=0;}
inline Skill* AttackSkill(Unit*u){D2_ASSERT(u);auto list=u->skills;if(!list)return nullptr;for(auto s=list->first;s;s=s->next)if(s->record->id==0&&s->owner==-1)return s;return nullptr;}
inline SkillRecord* SkillRecordOf(Skill*s){if(!s)return nullptr;return s->record;}
inline void ToHit(unsigned char dataset,Unit*u,int*out,int leftWeapon,Skill*skill,Unit*weapon){*out=AttackRate(u);D2_ASSERT(skill);if(!weapon)weapon=LeftWeapon(InventoryOf(u));if(weapon&&ItemType(weapon)==38)*out=0;int bonus=SKILLS_GetWeaponMasteryBonus(u,weapon,skill,0)+STATLIST_UnitGetItemStatOrSkillStatValue(u,119,0);auto record=SkillRecordOf(skill);int base=*out;*out=base+base*(record->toHit+bonus)/100;if(u->type==0){auto record=CharStats(dataset,u->classId);if(record)*out+=record->toHit;}}

static __forceinline int ShrineStatBonus(unsigned char dataset,int nUnused,int stat,int amount,Unit*u) {Unit*weapon=nullptr;if(u){auto inventory=InventoryOf(u);if(inventory)weapon=LeftWeapon(inventory);}int value;switch(stat){case 11:case 27:case 39:case 41:case 43:case 45:case 85:case 171:return amount;case 19:{auto skill=AttackSkill(u);ToHit(dataset,u,&value,1,skill,weapon);return amount*value/100;}case 21:{bool twoHanded=false;if(PLAYER_GetWeaponForSkill(u)||(!ExcludesSecondary(u)&&weapon))twoHanded=Wield(u,InventoryOf(u),0)==2;if(twoHanded)value=Value(u,23,0);else value=Value(u,21,0);return amount*value/100;}default:value=Value(u,stat,0);break;}return amount*value/100;}
// 0x0000000140391F80
int OBJMODE_CalculateShrineStatBonus(unsigned char dataset,int nUnused,int stat,int amount,Unit*u){ return ShrineStatBonus(dataset, nUnused, stat, amount, u); }
