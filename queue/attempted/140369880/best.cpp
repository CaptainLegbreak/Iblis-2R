#include "D2Assert.h"
struct Game{char prefix[0x106];unsigned char version;};struct Unit;struct Room;
struct Skill{char prefix[0x1B8];int minimum,perLevel;};
// Full Skills3363 area-effect role and exact466300 effect38 caller. This local
// modern physical view preserves all64 callback-payload bits actually forwarded
// at+28. No claim that older callback-specific INT declarations imply narrowing.
using AreaFn=int(*)(Game*,Unit*,Unit*,int,unsigned long long);
struct Effect{unsigned flags;Unit*unit;int skill,x,y,param,level,unused24;unsigned long long payload;AreaFn callback;};
static_assert(sizeof(Effect)==0x38,"actual effect");
struct FindArg{unsigned flags;unsigned unused4;unsigned long long unknown8;Unit*unit,*excluded;int x,y,size,maxEntries,index;unsigned unused34;void*field;void*test;unsigned long long tail48,tail50;};
static_assert(sizeof(FindArg)==0x58,"actual complete matchedUnitFind arg extent");
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00*sub_0000000140B3AC60(); // 0x0000000140B3AC60
// Actual growable3word unit-pointer container from matched2DFEC0/39C890;
// all outputs initialized, destructor respects signed borrowed-capacity flag.
struct UnitArray{Unit**data;unsigned long long count;long long capacity;UnitArray():data(nullptr),count(0),capacity(0){}__forceinline~UnitArray(){if(capacity>=0)sub_0000000140B3AC60()->Free(data);}Unit**begin(){return data;}Unit**end(){return data+count;}};
struct FindData{UnitArray units;Room*room;void*test;FindArg*args;unsigned flags;int x,y,size;};
static_assert(sizeof(FindData)==0x40,"matched result header");
Skill*GetSkill(unsigned char,int); // 0x0000000140067390
Room*UNITS_GetRoom(Unit*); // 0x0000000140237CA0
Room*COLLISION_GetRoomBySubTileCoordinates(Room*,int,int); // 0x0000000140255D60
int UNITFINDS_FindAllMatchingUnitsInNeighboredRooms(unsigned char,FindData*); // 0x0000000140295F50
__forceinline int SkillParam(Game*g,int id,int level){auto row=GetSkill(g->version,id);if(!row){return 0;}if(level<=0){return 0;}return row->minimum+(level-1)*row->perLevel;}
// Full primary Skills3363 + current growableresult-container adaptation. Actual
// retail checks are effect and callback nonnull; obsoleteIsBadCodePtr absent.
// 0x0000000140369880
void SKILLS_ApplyAreaEffect(Game*g,Effect*effect){D2_ASSERT(effect);D2_ASSERT(effect->callback);int size=effect->param;if(!size)size=SkillParam(g,effect->skill,effect->level);
 FindArg args={};args.flags=effect->flags;args.unit=effect->unit;args.x=effect->x;args.y=effect->y;args.size=size;
 auto room=COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(effect->unit),effect->x,effect->y);if(room){FindData found{};found.room=room;found.test=nullptr;found.args=&args;found.flags=effect->flags;found.x=effect->x;found.y=effect->y;found.size=size;UNITFINDS_FindAllMatchingUnitsInNeighboredRooms(g->version,&found);for(auto target:found.units)effect->callback(g,effect->unit,target,effect->level,effect->payload);}
}
