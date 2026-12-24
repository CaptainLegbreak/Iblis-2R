#include "D2Assert.h"
struct SkillNode{char pad[0x14];unsigned flags;};struct SkillList{char pad[0x18];SkillNode*current;};
struct D2UnitStrc{char pad[0x100];SkillList*skills;char pad108[0xb5];unsigned char version;};
struct Mode{int a,b,needsSkill,enabled,e;};
extern const Mode g_000000014156F1E0[]; // 0x000000014156F1E0
extern const Mode g_000000014156F0A0[]; // 0x000000014156F0A0
extern const Mode g_000000014156F320[]; // 0x000000014156F320
struct Record_1400670E0{char pad[0x3d];unsigned char flags;};
Record_1400670E0* sub_00000001400670E0(unsigned char,int); // 0x00000001400670E0
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline int MonsterFlag(unsigned char version,int id){auto r=sub_00000001400670E0(version,id);if(r)return r->flags&1;return 0;}
// 0x0000000140238C20
int sub_0000000140238C20(D2UnitStrc*unit,int type,int id,int mode){const Mode*entry;switch(type){case 0:entry=&g_000000014156F320[mode];break;case 1:if(MonsterFlag(Version(unit),id)){if(mode==2||mode==15)return 1;return 0;}entry=&(id>=410?g_000000014156F0A0:g_000000014156F1E0)[mode];break;default:D2_ASSERT(static_cast<unsigned>(type)<=1);return 0;}if(entry->b)return 1;if(entry->a){D2_ASSERT(unit);auto skills=unit->skills;if(skills&&skills->current)if((skills->current->flags&0x1001)==1)return 1;}return 0;}
