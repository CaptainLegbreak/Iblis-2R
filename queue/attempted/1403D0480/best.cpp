#include "D2Assert.h"
extern "C" void* memcpy(void*,const void*,unsigned long long);
union CoordValue{unsigned long long raw;struct{int x,y;}words;};
// Complete verified generic hash helper, private noinline exposes actual preserved R8, independently compared at ownVA.
// Returns the head of the unit hash bucket for a unit type and GUID (128 buckets per type), or null for an unknown
// type. The game keeps the lists in the order players, monsters, objects, items, missiles.
struct D2UnitStrc;
struct D2GameStrc
{
    char _unk0x00[0x21D8];struct Control*control;char pad21E0[0x50];
    D2UnitStrc* pPlayerList[128];       // 0x2230
    D2UnitStrc* pMonsterList[128];      // 0x2630
    D2UnitStrc* pObjectList[128];       // 0x2A30
    D2UnitStrc* pItemList[128];         // 0x2E30
    D2UnitStrc* pMissileList[128];      // 0x3230
};

__declspec(noinline)
// 0x000000014032BC10
static D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}


struct Room;struct Coord{int x,y;};struct DynamicPath{unsigned short pad0,x,pad4,y;};struct StaticPath{char pad[0x10];Coord coord;};
struct D2UnitStrc{int type,classId;unsigned id;int mode;char pad10[0x28];union{DynamicPath*dynamic;StaticPath*fixed;};char pad40[0x118];D2UnitStrc*next;};
struct Quest{int id,pad4;D2GameStrc*game;char pad10[0x61];unsigned char cainSpawned,pending;char pad73[0x19];unsigned cainId,objectId;unsigned char initialized;char pad95[0x17];int x,y;char padB4[5];unsigned char special;char padBA[4];unsigned char portalSpawned;char padBF[13];unsigned portalId;char padD0[0x240];Quest*next;};
struct Control{Quest*first;};
Room* UNITS_GetRoom(D2UnitStrc*); // 0x0000000140237CA0
// iblis: differs equivalent known gameplay unit/room prefix, full oneformal accessor.
void SpawnCain(D2GameStrc*,Room*,int,int); // 0x00000001403CC540
Room* sub_0000000140255D60(Room*,int,int); // 0x0000000140255D60
// iblis: differs equivalent known actual room coordinate-membership type.
D2UnitStrc* AllocUnit(int,int,int,int,D2GameStrc*,Room*,unsigned short,int,int,void*); // 0x000000014032B170
// Complete tenformal SUNIT_AllocUnitData gameplay API: current caller retains actual room,ushortflags1,mode1,GUID0,contextnullptr.
inline Quest* GetQuest(D2GameStrc*g,int id){if(!g->control)return nullptr;for(auto*q=g->control->first;q;q=q->next)if(q->id==id)return q;return nullptr;}
inline D2UnitStrc* Server(D2GameStrc*g,int type,unsigned id){D2_ASSERT(g);auto head=sub_000000014032BC10(type,g,id);if(!head)return nullptr;for(auto*u=*head;u;u=u->next)if(u->id==id)return u;return nullptr;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->fixed->coord.x;default:if(u->dynamic){D2_ASSERT(u->dynamic);return u->dynamic->x;}return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->fixed->coord.y;default:if(u->dynamic){D2_ASSERT(u->dynamic);return u->dynamic->y;}return 0;}}
// Non-original explicit packed coordinate value (MSVC union view) plus volatile local snapshot models the observed packedcopy and upper-word local reload; dynamic coordinate semantics unchanged.
inline void Coords(D2UnitStrc*u,Coord*c){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:unsigned long long value;memcpy(&value,&u->fixed->coord,8);volatile CoordValue snapshot;snapshot.raw=value;c->x=(int)value;c->y=snapshot.words.y;break;default:if(u->dynamic){c->x=u->dynamic->x;c->y=u->dynamic->y;}else{c->x=0;c->y=0;}break;}}
inline void InitCain(D2GameStrc*g,D2UnitStrc*u,Room*r,int x,int y){auto q=GetQuest(g,4);if(!q)return;q->objectId=u?u->id:-1;q->initialized=1;q->x=x;q->y=y;if(q->pending==1&&!q->cainSpawned)SpawnCain(g,r,x,y);}
// Actual fullsource Codex a1q4 CainPortal+Init54 andsupportedunpaired5DBC80, currentquestfieldsinline. Complete generic hash helper above independently compared, source-known ordinary lookup retained.
// 0x00000001403D0480
void ACT1Q4_SpawnCainPortalInTown(D2GameStrc*g,D2UnitStrc*unit){auto q=GetQuest(g,4);if(!q)return;q->special=1;q->pending=1;if(q->initialized!=1)return;auto object=Server(g,2,q->objectId);if(!object)return;auto room=UNITS_GetRoom(object);int x=X(object);int y=Y(object);InitCain(g,object,room,x,y);if(q->cainSpawned!=1)return;auto cain=Server(g,1,q->cainId);if(!cain)return;Coord coord;Coords(cain,&coord);room=sub_0000000140255D60(UNITS_GetRoom(cain),coord.x,coord.y);if(!room)return;auto portal=AllocUnit(2,0xBD,coord.x,coord.y,g,room,1,1,0,nullptr);if(portal){q->portalSpawned=1;q->portalId=portal?portal->id:-1;}}
