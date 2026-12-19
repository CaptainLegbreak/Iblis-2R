#include "D2Assert.h"
struct SkillNode{char pad[0x14];unsigned flags;};struct SkillList{char pad[0x18];SkillNode*current;};
struct D2UnitStrc{char pad[0x100];SkillList*skills;char pad108[0xb5];unsigned char version;};
struct Mode{int a,b,needsSkill,enabled,e;};
extern const Mode g_0000000141638F00[]; // 0x0000000141638F00
extern const Mode g_0000000141639040[]; // 0x0000000141639040
extern const Mode g_0000000141639180[]; // 0x0000000141639180
struct Record_14006CAE0{char pad[0x3d];unsigned char flags;};
Record_14006CAE0* sub_000000014006CAE0(unsigned char,int); // 0x000000014006CAE0
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline int MonsterFlag(unsigned char version,int id){auto r=sub_000000014006CAE0(version,id);if(r)return r->flags&1;return 0;}
// 0x000000014027FBC0
int sub_000000014027FBC0(D2UnitStrc*unit,int type,int id,int mode){const Mode*entry;switch(type){case 0:entry=&g_0000000141639180[mode];break;case 1:if(MonsterFlag(Version(unit),id)){if(mode==2||mode==15)return 1;return 0;}entry=&(id>=410?g_0000000141639040:g_0000000141638F00)[mode];break;default:D2_ASSERT(static_cast<unsigned>(type)<=1);return 0;}if(entry->b)return 1;if(entry->a){D2_ASSERT(unit);auto skills=unit->skills;if(skills&&skills->current)if((skills->current->flags&0x1001)==1)return 1;}return 0;}
