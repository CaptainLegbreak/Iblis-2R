// Full primary SkillNec516 Start17; source-known current usable-corpse role, opaque unchanged.
#include "D2Assert.h"
struct GamePrefix;struct D2UnitStrc;struct Path{char gap[0x70];D2UnitStrc*target;};struct D2UnitStrc{int type;char gap4[0x34];Path*path;};
void Validate(GamePrefix*,D2UnitStrc*); // 0x0000000140378760
// iblis: differs complete currentcaller passes gameRCX/unitRDX; weak one-slot legacy prototype cannot describe actual two-slot call, opaque unchanged.
inline D2UnitStrc* Target(GamePrefix*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;auto w=reinterpret_cast<unsigned long long>(p->target);return reinterpret_cast<D2UnitStrc*>(w!=reinterpret_cast<unsigned long long>(u)?w:0);}
struct Level{char gap[0x1f8];int id;};struct DrlgRoom{char gap[0x90];Level*level;};struct D2ActiveRoomStrc{char gap[0x18];DrlgRoom*drlg;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
inline int Town(D2ActiveRoomStrc*r){if(!r)return 0;switch(r->drlg->level->id){case 1:case 40:case 75:case 103:case 109:return 1;default:return 0;}}
int IsUsableCorpse(void*,int); // 0x0000000140294290
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
// Complete currentcaller preserves observed additional modezero after source-known usable-corpse Unit pointer; original added parameter identity not asserted, no callee/clobber/body work.
// 0x000000014045A2A0
int SKILLS_SrvSt17_Poison_CorpseExplosion(GamePrefix*g,D2UnitStrc*u,int skill,int level){auto target=Target(g,u);if(!target)return 0;if(Town(UNITS_GetRoom(target)))return 0;return IsUsableCorpse(target,0)!=0;}
