extern "C" int memcmp(const void*,const void*,unsigned long long);
#include "D2Assert.h"
struct Unit;struct Path{char pad[0x70];Unit*target;};struct Stats{char pad[0x1c];int flags;char pad20[0xb10];unsigned bits[16];};
struct Unit{int type,classId;char pad8[0x30];Path*path;char pad40[0x48];Stats*stats;char pad90[0x12d];unsigned char version;};struct Game;
struct Monster{char pad[5];unsigned char flags;};struct Tables{char pad[0x2d0];int count;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
Monster* Mon(unsigned char,int); // 0x0000000140067150
// iblis: differs actual known linked monster-record flagbyte5 projection.
int Usable(Unit*,int); // 0x000000014024D2D0
// iblis: differs actual same Unit prefix projection of complete submitted CanConsume two-slot ABI.
void Validate(Game*,Unit*); // 0x000000014032D070
// iblis: differs full actual SUnit.cpp718 validation game/unit ABI; return ignored.
inline Unit* PathTarget(Path*p){if(!p)return nullptr;return p->target;}
inline Unit* Target(Game*g,Unit*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto path=u->path;if(!path)return nullptr;auto word=reinterpret_cast<unsigned long long>(path->target);return reinterpret_cast<Unit*>(word!=reinterpret_cast<unsigned long long>(u)?word:0);}
inline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->count;}
// Complete generic masked state-query source from exact29D380.
// non-original: literal bit representation of established gdwBitMasks values for fixed inlined state118; no added table reads.
inline unsigned Check(Unit*u,int state){if(!u)return 0;switch(u->type){case 0:case 1:case 3:break;default:return 0;}if(state<0)return 0;if(state>=Count(u->version))return 0;auto stats=u->stats;if(!stats||stats->flags>=0||state>=0x1ff)return 0;return stats->bits[state>>5]&(1u<<(state&31));}
// non-original DWORD mask-value boundary: compare the actual integer flag-query result as four bytes against zero (validated equivalent predicate).
inline int Selectable(Unit*u){if(!u||!Usable(u,0))return 0;if(u->type!=1)return 0;auto row=Mon(u->version,u->classId);if(!row)return 0;unsigned flags=row->flags&16;unsigned zero=0;if(!memcmp(&flags,&zero,sizeof flags))return 0;return 1;}
// Full primary SkillBar287 plus actual generic State query, fresh source boundary after prior fixed-state-only attempts.
// 0x00000001404236F0
int SKILLS_SrvSt33_FindPotion_GrimWard(Game*g,Unit*u,int skill,int level){auto target=Target(g,u);if(!target)return 0;int result=Selectable(target);if(!result)return 0;if(Check(target,118))return 0;return result;}
