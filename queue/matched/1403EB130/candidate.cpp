#include "D2Assert.h"
struct Unit{int type,index,id;unsigned mode;};struct Seed{unsigned low,high;};struct Game{char gap[0x106];unsigned char version;char gap107[0x69];unsigned frame;};struct ObjectRecord{char gap[0x9c];unsigned frames1;char tail[0xc8];};struct Op{Game*game;Unit*object;Unit*player;Seed*seed;int index;};
void UNITS_ChangeAnimMode(Unit*,int); // 0x000000014027F320
ObjectRecord* GetObject(unsigned char,unsigned); // 0x000000014029C050
// iblis: differs actual objectrecord physical prefix exposes currentframecount9C, complete168-byte extent.
void Event(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x0000000140336310
// iblis: differs actual same ordinary object/game pointer prefixes and full8formals; nativeunsignedframe ABI.
Unit* Drop(Op*,int); // 0x00000001403EECE0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
unsigned char Interact(Unit*); // 0x000000014027D9A0
// iblis: differs same ordinary unitpointer physicalprefix; canonical D2UnitStrc_14027D9A0 is the accessor view of this unit, not a different runtime object.
void Trap(Op*,unsigned char); // 0x00000001403E7510
// iblis: differs source-proven ordinary operation-context prefix, canonical byte operation.
struct Context;
unsigned short OBJRGN_GetTrapMonsterId(Context*op);   // 0x0000000140336F00
void SpawnTrap(Op*,short); // 0x00000001403E6F90
// iblis: differs same ordinary operation context; verified3E6F90 definition proves current2-formal short-ID API and hardcodes actual mode8 internally, unlike legacy3-formal primary.
inline unsigned Mode(const Unit*u){return u?u->mode:0;}
__forceinline unsigned Random(Seed*s){unsigned long long n=0x6ac690c5ull*s->low+s->high;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return (unsigned)n;}
// Noncryptographic ordinary game seed helper source ObjMode/SEED, no protection functionality.
// Full modern58EDD0+primaryObjMode2669, ordinarycasket loot/trap, fullSpawn3formal preserved.
// 0x00000001403EB130
int OBJECTS_OperateFunction01_Casket(Op*o,int operate){if(Mode(o->object))return 0;if(!Drop(o,0))return 1;UNITS_ChangeAnimMode(o->object,1);auto r=GetObject(o->game->version,o->index);Event(o->game,o->object,1,o->game->frame+1+(r->frames1>>8),nullptr,0,0,0);if(Random(o->seed)%10000>=0x2000)SpawnTrap(o,(short)OBJRGN_GetTrapMonsterId((Context*)o));Trap(o,Interact(o->object)&0x7f);D2_ASSERT(Mode(o->object)!=0);return 1;}

// Non-original equivalent range predicate: unsigned modulo10000 is in[0,9999], so nonzeroFFFFE000 bits is exactly >=8192. No random draws or observable operations changed.
