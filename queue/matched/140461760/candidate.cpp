#include "D2Assert.h"
struct Game{char pad[0x106];unsigned char version;};struct Unit;struct Event;struct StatList;struct StatRecord;struct Record_1400F94C0;
struct AI{char pad[0x60];Game*game;int ownerId,ownerType;};struct MonsterData{char pad[0x1A];unsigned char flags;char pad1B[0x1D];AI*ai;};struct Seed{unsigned low,high;};
struct Unit{int type,classId,id,mode;MonsterData*data;char pad18[0x10];Seed seed;char pad30[0x58];StatList*stats;char pad90[0x50];Event*events;char padE8[0x3C];unsigned flags,flagsEx;int context;char pad130[0x8D];unsigned char version;};
Unit* ServerUnit(Game*,int,int); // 0x00000001403772D0
// iblis: differs equivalent ordinary game/unit prefix pointers for actual generic unit lookup, full threeformals retained.
inline Unit* Owner(Unit*u){if(!u||u->type!=1)return nullptr;auto data=u->data;if(!data)return nullptr;auto ai=data->ai;if(!ai||!ai->game)return nullptr;return ServerUnit(ai->game,ai->ownerType,ai->ownerId);}
// Complete primary AIGeneral.cpp509 minionowner operation, current x64 monsterdata/AI prefix views. No alternate callee contract.
struct Damage{char pad[0x134];int total;};struct Record_14006CAE0{char pad[0x1C4];short skill;};struct Skill{char pad[0x1C8];int parameter5;};
Record_14006CAE0* MonRecord(unsigned char,int); // 0x000000014006CAE0
void* GetSkill(unsigned char,int); // 0x000000014006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
Record_1400F94C0* Cost(unsigned char,int); // 0x00000001400F94C0
int GetTotal(StatList*,int,StatRecord*); // 0x0000000140250F10
void SetStat(Unit*,int,int,unsigned short); // 0x0000000140254410
// iblis: differs actual submitted254410 definition uses ushort layer, majority legacy callerdeclarations use int; actual layerzero retained.
inline int Stat(Unit*u,int stat){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto record=Cost(u->version,stat);if(!record)return 0;return GetTotal(list,stat<<16,reinterpret_cast<StatRecord*>(record));}
inline int Dead(Unit*u){if(!u)return true;if(u->flags&0x10000)return true;switch(u->type){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:if(u->flagsEx&0x4000000)return 1;return 0;}}
inline int ClassId(Unit*u){D2_ASSERT(u);return u->classId;}
inline int Param5(unsigned char v,int id){auto record=(const Skill*)GetSkill(v,id);if(!record)return 0;return record->parameter5;}
inline int ApplyRatio_293A70(int value,int multiplier,int divisor){if(!divisor)return 0;if(value>0x100000){if(divisor>(value>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)multiplier*(unsigned int)(value/divisor));}if(multiplier>0x10000){if(divisor>(multiplier>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)value*(unsigned int)(multiplier/divisor));}return (int)((unsigned int)multiplier*(unsigned int)value)/divisor;}
// Source primary SkillNec.cpp2725/005C6690 +supportedunpaired55B0C0, exacttableordinal26. Ordinary minion damage share, real AIowner/death/stat/ratio helpers. Current generic death flag is the observed flagsEx4000000 adaptation.
// 0x0000000140461760
int sub_0000000140461760(Game*game,int event,Unit*unit,Unit*target,Damage*damage,int skill,int level,int context){if(!unit||!damage)return 0;if(unit->type!=1)return 0;if(damage->total<=0)return 0;auto owner=Owner(unit);if(!owner||Dead(owner))return 0;int life=Stat(owner,6);if(life<0x100)return 0;auto row=MonRecord(game->version,ClassId(unit));if(!row)return 0;if(row->skill>=0){int amount=ApplyRatio_293A70(damage->total,Param5(game->version,row->skill),100);life-=amount;if(life<0x100)life=0x100;SetStat(owner,6,life,0);damage->total-=amount;damage->total=damage->total>0?damage->total:0;return 1;}return 0;}
