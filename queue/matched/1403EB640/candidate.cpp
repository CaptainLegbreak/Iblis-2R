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
void SpawnTrap(Op*,int,int); // 0x00000001403E6F90
// Full primary SpawnTrapMonster actual3formals including animmode8 retained; no inferred omission.
inline unsigned Mode(const Unit*u){return u?u->mode:0;}
__forceinline unsigned Random(Seed*s){unsigned long long n=0x6ac690c5ull*s->low+s->high;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return (unsigned)n;}
// Noncryptographic ordinary game seed helper source ObjMode/SEED, no protection functionality.
// Full modern58EED0+primaryObjMode3475, currentretail modechangedassert and return0 alreadyused, obsolete1.14d collision/flagwork not present.
// 0x00000001403EB640
int OBJECTS_OperateFunction14_Corpse(Op*o,int operate){if(Mode(o->object))return 0;Drop(o,0);auto r=GetObject(o->game->version,o->index);UNITS_ChangeAnimMode(o->object,1);Event(o->game,o->object,1,o->game->frame+1+(r->frames1>>8),nullptr,0,0,0);Trap(o,Interact(o->object)&0x7f);D2_ASSERT(Mode(o->object)!=0);return 1;}
