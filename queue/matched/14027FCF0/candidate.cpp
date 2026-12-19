#include "D2Assert.h"
struct Skill{short id;};struct SkillNode{Skill*skill;};struct SkillList{char pad[0x18];SkillNode*current;};
struct D2UnitStrc{char pad[0x100];SkillList*skills;char pad108[0xb5];unsigned char version;};
struct Mode{int a,b,needsSkill,enabled,e;};
extern const Mode g_0000000141638F00[]; // 0x0000000141638F00
extern const Mode g_0000000141639040[]; // 0x0000000141639040
extern const Mode g_0000000141639180[]; // 0x0000000141639180
struct Record_1401B7560{char pad[0x26];unsigned char flags;};
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
// iblis: differs verified submitted 14006CD90 returns the concrete skill record pointer; older void-pointer declarations omit its layout.
// 0x000000014027FCF0
int sub_000000014027FCF0(D2UnitStrc*unit,int type,int id,int mode){const Mode*entry;switch(type){case 0:entry=&g_0000000141639180[mode];break;case 1:entry=&(id>=410?g_0000000141639040:g_0000000141638F00)[mode];break;default:D2_ASSERT(static_cast<unsigned>(type)<=1);return 0;}if(entry->enabled)return 1;if(entry->needsSkill){D2_ASSERT(unit);auto skills=unit->skills;if(skills&&skills->current){auto r=sub_000000014006CD90(unit->version,skills->current->skill->id);return r->flags&8;}}return 0;}
