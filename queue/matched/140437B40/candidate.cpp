// Primary supported source: SKILLS_ApplyRedemptionEffect (Codex SkilPal.cpp005D0C40), full verified93847 source and current wholeflow (life6/mana8, state99, threecalc, %100 noncrypto gameplayseed). Actual ordinary helper bodies from verified current stat/state callers.
#include "D2Assert.h"
struct D2SeedStrc{unsigned low,high;};struct StatRecord;struct StatList{char pad[0x1C];int ownership;char tail[0xB30 - 0x20];unsigned* states(){return reinterpret_cast<unsigned*>(reinterpret_cast<char*>(this)+0xAF0);}};
struct Unit{int type,classId,id,mode;char pad10[0x18];D2SeedStrc seed;char pad30[0x58];StatList* stats;char pad90[0x94];unsigned flags,flagsEx;char pad12C[0x91];unsigned char version;};
struct Game{char pad[0x106];unsigned char version;};
struct Skill{char pad[0x190];int calc[3];};
void* GetSkill(unsigned char,int); // 0x0000000140067390
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
int CanConsume(Unit*,int); // 0x000000014024D2D0
// iblis: differs typed equivalent unit prefix; actual submitted definition294290 proves includeDead second argument and Unit pointer use, callers erase it to void*.
int Formula(unsigned char,Unit*,int,int,int); // 0x000000014028D240
// iblis: differs current typed unit prefix is the canonical gameplay unit; full five formula arguments retained.
int STATLIST_GetMaxLifeFromUnit(Unit*); // 0x000000014020FA50
int STATLIST_GetMaxManaFromUnit(Unit*); // 0x000000014020FAB0
StatRecord* GetStatRecord(unsigned char,int); // 0x00000001400DD5D0
// iblis: differs opaque stat-record pointer forwarded unchanged to canonical250F10; no alternate record layout claimed.
int GetTotal(StatList*,int,StatRecord*); // 0x000000014020BB70
void STATLIST_SetUnitStat(Unit*,int,int,unsigned short); // 0x000000014020E5D0
// iblis: differs actual submitted254410 definition has unsigned short layer; other caller declarations use int, constant zero ABI is identical.
struct Tables{char pad[0x298];int count;};struct D2DataTablesSlotStrc{Tables* tables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
struct Record_140180910{char pad[0x12];unsigned char flags;};
Record_140180910* StateRecord(unsigned char,int); // 0x0000000140180910
void Refresh(Unit*); // 0x0000000140262540
// iblis: differs equivalent actual unit prefix pointer and flag layout for canonical D2UnitStrc; complete Refresh remains opaque.
__forceinline Tables* DataTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables;}
inline int UnitStat(Unit* u,int stat,unsigned short layer){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto record=GetStatRecord(u->version,stat);if(!record)return 0;return GetTotal(list,(stat<<16)+layer,record);}
inline D2SeedStrc* GetSeed(Unit* u){D2_ASSERT(u);return &u->seed;}
inline unsigned Random(D2SeedStrc* s){unsigned long long value=0x6AC690C5ull*s->low+s->high;s->low=(unsigned)value;s->high=(unsigned)(value>>32);return (unsigned)value;}
// Non-original explicit signed pointer index width models observed 64-bit trailing-word addressing; count quotient remains signed32.
// Full source-known state toggle operation, same real stat-list trailing words and state-record dirty flag as exact3DA7C0/3D71E0 callers; no complete storage extent claimed.
inline void ToggleState(Unit* u,int state){auto tables=DataTables(u?u->version:0);if(state>=0&&state<tables->count){auto list=u->stats;if(list&&list->ownership<0){unsigned mask=1u<<(state&31);int index=state>>5;unsigned old=list->states()[index];list->states()[index]=old|mask;if(!(old&mask)){auto version=u?u->version:0;auto count=DataTables(version)->count;list->states()[index+static_cast<long long>((count+31)/32)]|=mask;auto record=StateRecord(version,state);if(record&&(record->flags&2))u->flagsEx|=8;}}Refresh(u);}}
inline void SetFlag(Unit* u,unsigned flag,bool set){D2_ASSERT(u);if(u){if(set)u->flags|=flag;else u->flags&=~flag;}}
// 0x0000000140437B40
int sub_0000000140437B40(Game* game,Unit* unit,Unit* corpse,int skill,int level,int skip){auto row=(const Skill*)GetSkill(game->version,skill);if(!row||!corpse||!CanConsume(corpse,0))return 0;if(!skip){int chance=Formula(game->version,unit,row->calc[0],skill,level);if((int)(Random(GetSeed(unit))%100)>=chance)return 0;}const int lifeBonus=Formula(game->version,unit,row->calc[1],skill,level)<<8;const int maxLife=STATLIST_GetMaxLifeFromUnit(unit);const int life=lifeBonus+UnitStat(unit,6,0);STATLIST_SetUnitStat(unit,6,maxLife<life?maxLife:life,0);const int manaBonus=Formula(game->version,unit,row->calc[2],skill,level)<<8;const int maxMana=STATLIST_GetMaxManaFromUnit(unit);const int mana=manaBonus+UnitStat(unit,8,0);STATLIST_SetUnitStat(unit,8,maxMana<mana?maxMana:mana,0);ToggleState(corpse,99);SetFlag(corpse,4,false);SetFlag(corpse,2,false);return 1;}
