#include "D2Assert.h"
extern "C" void*memcpy(void*,const void*,unsigned long long);
#pragma intrinsic(memcpy)
struct Unit;struct Game;struct List;struct EventNode{unsigned char type;char a1[0x37];EventNode*next;};
struct Stats{char a[0x1C];int flags;char b[0xB0];List*first,*second;char c[0xB30-0xE0];};
struct List{char a[0x1C];int flags,state;float expire;char a28[0x40];List*next;};
struct MonsterData{char a[0x1A];unsigned char typeFlags;char a1B[0x15];unsigned char flags30;char a31[0x57];unsigned char config[16];};
struct Unit{int type,cls,id,mode;MonsterData*data;char a18[0x70];Stats*stats;char a90[0x48];Game*game;char aE0[0x48];unsigned flagsEx;char a12C[0x1C];EventNode*events;char a150[0x6D];unsigned char version;};
struct Game{char a[0x101];unsigned char gameType;char a102[2];unsigned char difficulty,pad105,version,pad107;int rules;char a10C[0x64];int frame;};
struct Record_14006CAE0{char a[0x3C];unsigned flags;char a40[0x17A];signed char cold[3];};
struct Record_1401B75D0{char a[0x12];unsigned char flags;};struct Difficulty{char a[0x10];int freezeDiv;char a14[0x70];};
struct Tables{char a[0x2D0];int states;char b[0x1244];Difficulty*difficulty;unsigned long long count;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
Record_14006CAE0*sub_000000014006CAE0(unsigned char,int); // 0x000000014006CAE0
Record_1401B75D0*sub_00000001401B75D0(unsigned char,int); // 0x00000001401B75D0
void*sub_00000001402B5C00(unsigned char,int,int); // 0x00000001402B5C00
List*sub_0000000140253420(unsigned,unsigned,int,unsigned); // 0x0000000140253420
void sub_0000000140253E30(Unit*,List*,int); // 0x0000000140253E30
void sub_0000000140255AD0(List*,void(*)(Unit*,int,List*)); // 0x0000000140255AD0
// Known unchanged callback-setter API remains opaque; no protected body inspection or reconstruction.
void RemoveFreeze(Unit*,int,List*); // 0x0000000140394790
// Full primary SUnitDmg845 RemoveFreezeState role; opaque callback address only.
void Refresh(Unit*); // 0x00000001402AA2B0
void Event(Game*,Unit*,int,unsigned,int,int,int); // 0x0000000140336780
struct Game_140335020;struct Unit_140335020;
void sub_0000000140335020(Game_140335020*,Unit_140335020*); // 0x0000000140335020
void Cold(Unit*,Unit*,int); // 0x0000000140394230
// Independently source-correlated modern attacker/defender/length order.
__forceinline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
__forceinline unsigned*StateFlags(Stats*s){return reinterpret_cast<unsigned*>(reinterpret_cast<unsigned char*>(s)+0xB30);}
__forceinline bool Check(Unit*u,int state){if(u)switch(u->type){case 0:case 1:case 3:if(state>=0&&state<GetTables(u->version)->states){auto s=u->stats;return s&&s->flags<0&&(StateFlags(s)[state>>5]&(1u<<(state&31)))!=0;}}return false;}
__forceinline List*Find(Unit*u,int state){D2_ASSERT(u);auto s=u->stats;if(s&&s->flags<0&&state){for(auto l=s->first;l;l=l->next)if(l->state==state)return l;for(auto l=s->second;l;l=l->next)if(l->state==state)return l;}return nullptr;}
__forceinline Game*GetGame(Unit*u){D2_ASSERT(u);return u->game;}
__forceinline bool Boss(Record_14006CAE0*r,Unit*u){if(u&&u->type==1){if(!r)r=sub_000000014006CAE0(u->version,u->cls);if(r)return (r->flags&0x40)!=0;}return false;}
__forceinline bool Unique(Unit*u){return u&&u->type==1&&u->data&&(u->data->typeFlags&8)!=0;}
__forceinline bool Hireling(Unit*u){if(u&&u->type==1){auto r=sub_00000001402B5C00(u->version,u->version!=1,u->cls);return r&&*reinterpret_cast<int*>(static_cast<unsigned char*>(r)+0xC)!=0;}return false;}
__forceinline int ColdEffect(Game*g,Unit*u){if(!u||u->type!=1)return -50;auto r=sub_000000014006CAE0(g->version,u->cls);if(!r)return -50;return r->cold[g->difficulty];}
__forceinline void Toggle(Unit*u,int state){D2_ASSERT(u);if(state>=0&&state<GetTables(u->version)->states){auto s=u->stats;if(s&&s->flags<0){unsigned bit=1u<<(state&31),old=StateFlags(s)[state>>5]&bit;StateFlags(s)[state>>5]|=bit;if(!old){StateFlags(s)[(state>>5)+(GetTables(u->version)->states+31)/32]|=bit;auto r=sub_00000001401B75D0(u->version,state);if(r&&(r->flags&2))u->flagsEx|=8;}}Refresh(u);}}
__forceinline int FreezeDivisor(Game*g,Unit*u){unsigned char difficulty=g->difficulty;if(u->data&&(u->data->flags30&4)){unsigned char value[16];memcpy(value,u->data->config,16);difficulty=value[8];}auto t=GetTables(g->version);int index=difficulty?difficulty:0;if(index>=int(t->count))index=int(t->count)-1;return t->difficulty[index].freezeDiv;}
// Non-original full16-byte value-copy view preserves the observed complete16-byte monster rules snapshot; only known difficulty byte8 consumed. Default game difficulty/override role corroborated full primary.
__forceinline void Expire(List*l,int frame){if(frame>0)l->flags|=2;l->expire=float(frame);}
// Full primary SUnitDmg882 and complete398940 caller establish ordinary freeze role/all3inputs. Modern local rules override and float expiry retained; all external gameplay APIs opaque unchanged.
// 0x00000001403949C0
void Freeze(Unit*a,Unit*d,int length){if(length<=0)return;D2_ASSERT(d);int type=d->type;switch(type){case 0:Cold(a,d,length);return;case 1:if(Check(d,54))return;if(Boss(sub_000000014006CAE0(Version(a),short(d->cls)),d)||Unique(d)){Cold(a,d,length);return;}if(Hireling(d)){Cold(a,d,length);return;}break;}auto list=Find(d,1);auto game=GetGame(a);if(ColdEffect(game,d)>=0)return;if(d->type==1){int divisor=FreezeDivisor(game,d);D2_ASSERT(divisor);length/=divisor;}int end=game->frame+length;if(!list){Toggle(d,1);list=sub_0000000140253420(2,end,a->type,a->id);if(list)list->state=1;sub_0000000140255AD0(list,RemoveFreeze);sub_0000000140253E30(d,list,1);}else{int old=int(list->expire);if(old<end)Expire(list,end);else end=old;}Event(game,d,12,end,0,0,0);D2_ASSERT(d->type==1);for(auto e=d->events;e;){auto next=e->next;if(e->type==2)sub_0000000140335020(reinterpret_cast<Game_140335020*>(game),reinterpret_cast<Unit_140335020*>(e));e=next;}Event(game,d,2,game->frame+length+1,0,0,0);}
