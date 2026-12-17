// Non-original minimal combat unit/room prefixes; ordinary shared dead-state predicate and explicit town-level switch.
struct Unit{int type;char p4[8];int mode;char p10[0x114];unsigned flags,flagsEx;};struct Game;struct Level{char p[0x1f8];int id;};struct DrlgRoom{char p[0x90];Level* level;};struct D2ActiveRoomStrc{char p[0x18];DrlgRoom* room;};
int sub_0000000140255080(Unit*); // 0x0000000140255080
bool sub_0000000140284120(Unit*,int,int,unsigned char,unsigned char); // 0x0000000140284120
D2ActiveRoomStrc* UNITS_GetRoom(Unit*); // 0x000000014027EBF0
// iblis: differs canonical D2UnitStrc same observed unit prefix.
int sub_0000000140379B10(Game*,Unit*,Unit*,unsigned char); // 0x0000000140379B10
__forceinline int Dead(Unit* p){switch(p->type){case 0:return !p->mode||p->mode==17;case 1:return !p->mode||p->mode==12;default:return p->flagsEx&0x4000000;}}
// 0x000000014045A390
int sub_000000014045A390(Game* game,Unit* owner,Unit* target){if(!target||sub_0000000140255080(target))return 0;bool enabled=true;if(!sub_0000000140284120(target,enabled,enabled,enabled,enabled))return 0;if(target->flags&0x10000)return 0;if(Dead(target))return 0;auto room=UNITS_GetRoom(target);if(room){switch(room->room->level->id){case 1:case 40:case 75:case 103:case 109:return 0;}}if(!sub_0000000140379B10(game,owner,target,1))return 0;return 1;}


