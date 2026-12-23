#include "D2Assert.h"
struct SkillRow{short id;};struct Skill{SkillRow*row;Skill*next;char a10[4];unsigned flags;char a18[0xC];int x,y;char a2C[0xC];int level;char a3C[8];int owner;char a48[4];int excluded;};struct Skills{Skill*first;};
struct D2DynamicPathStrc{char a[0x64];int moveMask;};struct D2UnitStrc{int type;char a4[0x34];D2DynamicPathStrc*path;char a40[0xC0];Skills*skills;};
struct D2ActiveRoomStrc;
D2ActiveRoomStrc*UNITS_GetRoom(D2UnitStrc*); // 0x14027EBF0
int PATH_GetUnitCollisionPattern(D2UnitStrc*); // 0x14026CF30
void sub_000000014026CC80(D2DynamicPathStrc*,int); // 0x14026CC80
struct Room;
void COLLISION_ResetMaskWithPattern(Room*,int,int,int,int); // 0x1402AC750
struct Owner_1401414C0;
struct Item_1401414C0;
Item_1401414C0* sub_00000001401414C0(Owner_1401414C0* pOwner, int nIndex);   // 0x00000001401414C0
#pragma pack(push,1)
struct Entry_140610610{char prefix[0xC];void*handle;};
#pragma pack(pop)
extern Entry_140610610**g_0000000141E122A0; // 0x141E122A0
extern unsigned long long g_0000000141E122A8; // 0x141E122A8
void StopEntry(Entry_140610610*); // 0x14010D5D0
// PrimarySoundInst.cpp1146 StopSound handle search; current uses a vector and opaque pointer handles. Node+0C field packed layout follows actual current field, not extra padding.
__forceinline void StopSound(void*handle){if(handle){auto end=g_0000000141E122A0+g_0000000141E122A8;for(auto node=g_0000000141E122A0;node!=end;++node){auto entry=*node;if(entry->handle==handle){StopEntry(entry);return;}}}}
__forceinline Skill*Highest(D2UnitStrc*u,int id){D2_ASSERT(u);if(!u->skills)return nullptr;auto node=u->skills->first;if(!node)return nullptr;Skill*best=nullptr;do{if(node->row->id==id&&!node->excluded){if(!best)best=node;else if(node->owner==-1)best=node;else if(best->owner!=-1&&node->level>best->level)best=node;}node=node->next;}while(node);return best;}
__forceinline D2DynamicPathStrc*GetPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
// Complete primary SkillsBar870 collision-finish branch extracted in current build; exact287B parent1D2900 corroborates unit/id/third0 ABI. Third incoming role unrecovered, retained unused only because complete own target does not read it.
// All path/collision/sound APIs remain opaque known source roles; no downstream body changes.
// 0x1401D2A20
int sub_00000001401D2A20(D2UnitStrc*u,int id,int incoming3){auto skill=Highest(u,id);if(skill){const int type=u->type;const bool player=type==0;const int mask=player?0x80:0x100;auto path=GetPath(u);int x=skill->x,y=skill->y;int pattern=PATH_GetUnitCollisionPattern(u);auto room=UNITS_GetRoom(u);COLLISION_ResetMaskWithPattern(reinterpret_cast<Room*>(room),x,y,pattern,mask);sub_000000014026CC80(path,mask);path->moveMask=player?0x1C09:0x3C01;skill->flags=0;}StopSound(((void*)sub_00000001401414C0(reinterpret_cast<Owner_1401414C0*>(u), 0x9E3)));return 1;}
