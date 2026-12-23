#include "D2Assert.h"
struct Point{int x,y;};struct Path{unsigned short p0,x,p4,y;char gap8[8];Point coords;};struct Skill{char gap0[0x24];int param2,param3;char gap2C[8];unsigned char collisionMarked;};struct SkillList{Skill*first,*left,*right,*used;};
struct Unit{int type,cls;char gap8[0x30];Path*path;char gap40[0xC0];SkillList*skills;char gap108[0xB5];unsigned char version;};
struct Record_1401B7560{char gap0[0x110];short summon;};struct Record_14006CAE0{char gap0[0x54];short spawn;signed char x,y;};
struct Tables{char gap0[0xF98];int monsterCount;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs actual16Bdataset slot and consumed monster-countF98.
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs same actual Skills record, consumed summon110.
static __forceinline Record_1401B7560* Wr_sub_000000014006CD90(unsigned char aw0, int aw1) { return sub_000000014006CD90(aw0, aw1); }
Record_14006CAE0*sub_000000014006CAE0(unsigned char,int); // 0x14006CAE0
// iblis: differs same actual MonStats record consumedspawn54/x56/y57.
static __forceinline Record_14006CAE0* Wr_sub_000000014006CAE0(unsigned char aw0, int aw1) { return sub_000000014006CAE0(aw0, aw1); }
struct D2RoomCollisionGridStrc{int x,y,width,height;char gap10[0x10];unsigned short*mask;};
struct D2ActiveRoomStrc{char gap0[0x38];D2RoomCollisionGridStrc*grid;};
D2ActiveRoomStrc*UNITS_GetRoom(Unit*); // 0x14027EBF0
// iblis: differs compatible Unit/Room physical views.
static __forceinline D2ActiveRoomStrc* Wr_UNITS_GetRoom(Unit* aw0) { return UNITS_GetRoom(aw0); }
D2ActiveRoomStrc*COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*,int,int); // 0x14029DA80
// iblis: differs compatible actual Room projection.
static __forceinline D2ActiveRoomStrc* Wr_sub_000000014029DA80(D2ActiveRoomStrc* aw0, int aw1, int aw2) { return COLLISION_GetRoomBySubTileCoordinates(aw0, aw1, aw2); }
void sub_00000001402ACB80(D2ActiveRoomStrc*,int,int,unsigned); // 0x1402ACB80
// iblis: differs compatible actual Room projection/full4slots.
static __forceinline void Wr_sub_00000001402ACB80(D2ActiveRoomStrc* aw0, int aw1, int aw2, unsigned aw3) { sub_00000001402ACB80(aw0, aw1, aw2, aw3); }
__forceinline unsigned char Version(Unit*u){return (!u) ? 0 : u->version;}
__forceinline Skill*Used(Unit*u){D2_ASSERT(u);return (u->skills) ? u->skills->used : nullptr;}
// Actual Path.cpp asserted coordinate accessors, folded under caller nonnull tests.
__forceinline int PathX(Path*p){D2_ASSERT(p);return p->x;}
__forceinline int PathY(Path*p){D2_ASSERT(p);return p->y;}
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->coords.x;default:return (u->path) ? PathX(u->path) : 0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->coords.y;default:return (u->path) ? PathY(u->path) : 0;}}
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
// Labelled consumed position/id projection of complete ordinary
// MONSTERS_GetSpawnMode_XY (D2MOO Monsters898); unused mode output omitted only
// from this local abstraction, no marked external API or hiddenslot alteration.
__forceinline int SpawnPosition(Unit*u,int skill,Point*out){if(u&&u->type==1){auto r=Wr_sub_000000014006CAE0(u->version,u->cls);if(r){const int spawn=r->spawn;out->x=X(u)+r->x;out->y=Y(u)+r->y;return spawn;}}else{auto r=Wr_sub_000000014006CD90(Version(u),skill);if(r&&r->summon>=0&&r->summon<GetTables(u->version)->monsterCount){out->x=X(u);out->y=Y(u);return r->summon;}}return -1;}
// Modern extra cell publication: complete matched SetCell semantic geometry,
// same room lookup and observed mask1000, separate signed row/column offsets.
__forceinline void Cell(D2ActiveRoomStrc*room,int x,int y){room=Wr_sub_000000014029DA80(room,x,y);if(room){auto g=room->grid;if(g&&g->mask){x-=g->x;y-=g->y;y*=g->width;g->mask[static_cast<long long>(y)+static_cast<long long>(x)]|=0x1000;}}}
// Primary Client/UNIT/PlrSkills1474; tablevalidatedclassicStart36. Current extra
// collisionMarked34 and cell1000 are labelled local modern fields/effects.
// 0x1401C28A0
int sub_00000001401C28A0(Unit*u,int skill,int level){if(!Wr_sub_000000014006CD90(Version(u),skill))return 0;auto used=Used(u);if(!used)return 0;Point p{};if(SpawnPosition(u,skill,&p)<0)return 0;used->param2=p.x;used->param3=p.y;auto room=Wr_sub_000000014029DA80(Wr_UNITS_GetRoom(u),p.x,p.y);if(!used->collisionMarked)used->collisionMarked=1;Wr_sub_00000001402ACB80(room,p.x,p.y,0x100);Cell(room,p.x,p.y);return 1;}



