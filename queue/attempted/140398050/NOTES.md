
## 2r-lanes0406-esk (esk), 2026-12-19 21:08:16

Full source identity primarySUnitDmg1555 ApplyLeech +source-complete398940 parent establishes modernfour-slot order(game,attacker,defender,Damage180*). All actual stat/ratio/drain/conversion/hireling/overlay notification bodies from primary source; external APIs opaque. Localmodern damagecap includes elements whenflags40, capped against defenderHP, nativephys18/life120/mana124/stam128. MonsterData override flag4 at30 selects actual16B bonus snapshot at88 and its difficultybyte4; defaultdifficulty isgame104, record drainF2. Unknown snapshot bytes never interpreted/consumed; no arbitrary initializedpadding.

Two complete scratch bodies: first2175normalized with inferredbool phaseflags, corrected actualprimaryINT manaLeeched +observed scalar normal flag yields2191/native2282 (2212raw). Allthree retailasserts remain: versionedDifficulty tables, AddUnit actor contract, Seedroll actorcontract. Currentfullliteral source and allactual inputs retained; no EQUAL or helperclobber claim.

Remaining broad source shape: native has separate default/override bonus snapshot storage andlarger90frame vsours60, allocator/HP/stat snapshot RBP/RSI role differences, ratio-return scratchcolors, overlayRNG branch folding. Did not inventsnapshot fields, padding, sourceformal reuse, qualifiers or extraobservations to manufactureframe. No assertion/checker/ABI modifications or dependency/network/protection implementation. All32bit scaling represented storedlowbits explicitly; full sourceRatio retained64b large-product branches.
#include "D2Assert.h"
struct StatList;struct StatRecord;struct Record_1400F94C0;
struct Game{char gap0[0x104];unsigned char difficulty;char gap105;unsigned char version;};
struct Bonus{int unknown0;unsigned char difficulty;char unknown5[11];};
struct MonRecord{char gap[0xF2];unsigned char drain[3];};struct MonsterData{MonRecord*record;char gap8[0x28];unsigned flags;char gap34[0x54];Bonus bonus;};
struct Seed{unsigned low,high;};struct D2UnitStrc{int type,classId,id,mode;MonsterData*monster;char gap18[0x10];Seed seed;char gap30[0x58];StatList*stats;char gap90[0x48];Game*game;char gapE0[0x44];unsigned flags,flagsEx;char gap12C[0x91];unsigned char version;};
struct Damage{unsigned flags;char gap4[0x14];int physical;char gap1C[4];int magic;char gap24[8];int fire,light,cold;char gap38[0xE8];int life,mana,stamina;};
struct Difficulty{char gap0[0x1C];int lifeDiv,manaDiv;char gap24[0x60];};struct Tables{char gap0[0x1518];Difficulty*rows;int count;};struct Slot{Tables*table;void*unused;};
extern Slot g_aDataTables[4]; // 0x141E14C40
Record_1400F94C0*StatCost(unsigned char,int); // 0x1400F94C0
int GetTotal(StatList*,int,StatRecord*); // 0x140250F10
void SetStat(D2UnitStrc*,int,int,unsigned short); // 0x140254410
void AddBase(unsigned char,StatList*,int,int,unsigned short); // 0x140254130
int MaxLife(D2UnitStrc*); // 0x140256210
int MaxMana(D2UnitStrc*); // 0x140256270
int AddLife(D2UnitStrc*,int); // 0x140392FF0
void Convert(D2UnitStrc*,int*,int*,int*); // 0x140293F90
struct MonsterInfo{char gap[0xC];int enabled;};MonsterInfo*Monster(unsigned char,int,int); // 0x1402B5C00
void Overlay(void*,int); // 0x140281300
struct StatEvent{D2UnitStrc*unit;int stat,value;};char*Events(); // 0x14028B4C0
void Notify(char*,const StatEvent*); // 0x1400780C0
inline int Stat(D2UnitStrc*u,int id){if(!u)return 0;auto s=u->stats;if(!s)return 0;auto r=StatCost(u->version,id);if(!r)return 0;return GetTotal(s,id<<16,reinterpret_cast<StatRecord*>(r));}
__forceinline Tables*Data(unsigned char v){D2_ASSERT((unsigned char)(v-1)<=2);return g_aDataTables[v].table;}
inline const int&Min(const int&a,const int&b){return a<b?a:b;}inline const int&Max(const int&a,const int&b){return a<b?b:a;}
inline Difficulty*DifficultyRecord(Game*g){auto table=Data(g->version);int i=Min(Max((int)g->difficulty,0),table->count-1);return table->rows+i;}
inline bool Hireling(D2UnitStrc*u){if(!u||u->type!=1)return false;auto row=Monster(u->version,u->version!=1,u->classId);return row&&row->enabled;}
inline int ConvertedType(D2UnitStrc*u){int type=u?u->type:6;int id=u?u->classId:-1;int mode=u?u->mode:0;Convert(u,&type,&id,&mode);return type;}
__forceinline int Ratio(int value,int mult,int divisor){if(!divisor)return 0;if(value>0x100000){if(divisor>(value>>4))return(int)((long long)value*mult/divisor);return mult*(value/divisor);}if(mult>0x10000){if(divisor>(mult>>4))return(int)((long long)value*mult/divisor);return value*(mult/divisor);}return mult*value/divisor;}
inline void AddUnit(D2UnitStrc*u,int id,int value){D2_ASSERT(u);AddBase(u->version,u->stats,id,value,0);StatEvent event{u,id,value};Notify(Events()+0x5C8,&event);}
inline int AddMana(D2UnitStrc*u,int amount){if(amount<=0)return 0;int maximum=MaxMana(u);int current=Stat(u,8);int next=Min(current+amount,maximum);SetStat(u,8,next,0);return next!=maximum?amount:maximum-current;}
inline unsigned Roll(D2UnitStrc*u){D2_ASSERT(u);unsigned long long n=u->seed.high+0x6AC690C5ull*u->seed.low;u->seed.low=(unsigned)n;u->seed.high=(unsigned)(n>>32);return(unsigned)n;}
// FullprimarySUnitDmg1555 ApplyLeech +complete parent398940 proves current(game,attacker,defender,Damage*) order. Modern local monster bonus-difficulty snapshot and elemental physical-cap arithmetic are observed own-target fields, labelled physical views (unknown bonus bytes never consumed). All dependency APIs opaque; no network implementation or helperclobber claim.
// 0x140398050
void sub_0000000140398050(Game*g,D2UnitStrc*a,D2UnitStrc*d,Damage*p){if(!p->life&&!p->mana)return;int drain=100;if(d&&d->type==1){auto data=d->monster;if(!data||!data->record)return;Bonus bonus;bonus.difficulty=g->difficulty;if(data->flags&4)bonus=data->bonus;drain=data->record->drain[bonus.difficulty];if(drain<=0)return;}p->life=(int)((unsigned)p->life*64u);p->mana=(int)((unsigned)p->mana*64u);int normal;if(a&&a->type==0){auto row=DifficultyRecord(a->game);if(row->lifeDiv)p->life/=row->lifeDiv;if(row->manaDiv)p->mana/=row->manaDiv;normal=1;}else if(Hireling(a))normal=1;else normal=ConvertedType(a)==0;int physical=p->physical;if(p->flags&0x40)physical+=p->cold+p->light+p->fire+p->magic;physical=physical<Stat(d,6)?physical:Stat(d,6);if(!normal){int mana=Stat(d,8),stamina=Stat(d,10);p->life/=64;p->mana/=64;int total=Min(p->life,physical)+Min(p->mana,mana)+Min(p->stamina,stamina);if(total){if(drain!=100)total=Ratio(total,drain,100);int maximum=MaxLife(a);int current=Stat(a,6);total=Min(total,maximum-current);if(total>0){AddUnit(a,6,total);Overlay(a,151);}}return;}if(physical<=0)return;int manaLeeched=0;if(p->mana){int amount=Ratio(physical,p->mana,100);if(drain!=100)amount=Ratio(amount,drain,100);AddMana(a,amount/64);manaLeeched=1;}if(p->life){int amount=Ratio(physical,p->life,100);if(drain!=100)amount=Ratio(amount,drain,100);AddLife(a,amount/64);if(manaLeeched){if(!(Roll(a)&1))Overlay(a,151);else Overlay(a,152);}else Overlay(a,151);}else if(manaLeeched)Overlay(a,152);}
