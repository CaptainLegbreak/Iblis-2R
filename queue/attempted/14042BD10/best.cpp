#include "D2Assert.h"
struct Ai{char pad[0x80];int index;};struct Monster{char pad[0x38];Ai*ai;};struct Skill{char pad[0x24];int x,y,id,mode;unsigned char quantity;};struct SkillList{char pad[0x18];Skill*used;};
struct Event;struct Unit{int type;char pad4[12];Monster*data;char pad18[0xe8];SkillList*skills;char pad108[0x40];Event*events;char pad150[0x6d];unsigned char version;};struct Game{char gap[0x106];unsigned char version;};
struct Tables{char pad[0xf98];int count;};
struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
int sub_00000001402502E0(Unit*,int,int,int,int*,int*,int*); // 0x00000001402502E0
__forceinline Tables* GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
inline Ai* GetAi(Unit*u){if(u&&u->type==1){auto data=u->data;if(data)return data->ai;}return nullptr;}
// Complete actual Skills.cpp4100 and exact3B6880. This caller inlines it; seven realSpawnMode formals retained.
inline int GetSummon(Unit*u,int fromMonster,int skill,int level,int*mode,int*x,int*y){unsigned char version;if(!u)version=0;else version=u->version;int selected=sub_00000001402502E0(u,fromMonster,skill,level,mode,x,y);if(!(selected>=0&&selected<GetTables(version)->count)){selected=GetAi(u)->index;if(selected<=0||selected>=GetTables(version)->count)return -1;}return selected;}
struct Grid{int x,y,width,height;char gap[0x10];unsigned short*mask;};struct Room{char gap[0x38];Grid*grid;};struct Event{unsigned char type;char gap[0x37];Event*next;};
void* GetSkill(unsigned char,int); // 0x0000000140067390
Room* UNITS_GetRoom(Unit*); // 0x0000000140237CA0
// iblis: differs real ordinary Room pointer physicalprefix.
Room* RoomAt(Room*,int,int); // 0x0000000140255D60
// iblis: differs real Room pointer physicalprefix, coordinate API unchanged.
void Cross(Room*,int,int,unsigned); // 0x0000000140264E10
// iblis: differs actual existing ordinary crossmask roomprefix and32-bit mask.
void Uninterruptable(Unit*,int); // 0x000000014032EBF0
void Delete(Game*,Event*); // 0x00000001402EB5B0
// iblis: differs actual ordinary in-process event-node prefix; full2formals.
inline Skill* Used(Unit*u){D2_ASSERT(u);if(!u->skills)return nullptr;return u->skills->used;}
inline void SetMask(Room*r,int x,int y){r=RoomAt(r,x,y);if(r){auto grid=r->grid;if(grid&&grid->mask){x-=grid->x;y-=grid->y;y*=grid->width;grid->mask[(long long)y+x]|=0x1000;}}}
inline void Pattern(Room*r,int x,int y){Cross(r,x,y,0x100);SetMask(r,x,y);}
inline void DeleteEvents(Game*g,Unit*u){if(u){for(auto e=u->events;e;){auto next=e->next;if(e->type==1)Delete(g,e);e=next;}}}
// Full supported57E870+SkillMonst949, true Skills4100 GetSummon inline wrapper from independently exactStart62, Collisn1651 case1 and actual event deletion source.
// 0x000000014042BD10
int SKILLS_SrvSt49_Nest_EvilHutSpawner(Game*g,Unit*u,int skill,int level){if(!GetSkill(g->version,skill))return 0;auto used=Used(u);if(!used)return 0;int mode,x,y;const int id=GetSummon(u,1,skill,level,&mode,&x,&y);if(id<0)return 0;used->x=x;used->y=y;used->mode=mode;used->id=id;if(!used->quantity)used->quantity=1;auto r=RoomAt(UNITS_GetRoom(u),x,y);Pattern(r,x,y);Uninterruptable(u,1);DeleteEvents(g,u);return 1;}

// Primary SkillMonst949 returns0 for negative summon id without an assertion. The93847 added assertfalse is absent from95032; use the independently supported primary branch. Existing unit/version retail assertions retained.

// Labelled non-original independent output publication x/y/mode/id follows identical exactStart62 actual field phase; no value/operation changes.
