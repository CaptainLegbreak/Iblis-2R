// iblis: std:c++17
#include "D2Assert.h"
extern "C" float ceilf(float); // 0x00000001415A72F8
extern "C" void* memset(void*,int,unsigned long long);
struct Unit;struct StatList;struct StatRecord;struct Room;
struct Game{char pad0[0x104];unsigned char difficulty;char pad105;unsigned char version;char pad107[0x1D];int expansion;unsigned short flags;char pad12A[0x46];unsigned frame;char pad174[0x20BC];Unit*players[128];Unit*monsters[128];Unit*objects[128];Unit*items[128];Unit*missiles[128];};
struct Seed{unsigned low,high;};struct Coord{int x,y;};struct Path{unsigned short pad0,x,pad4,y;char pad8[0x18];Room*room;char pad28[0x20];unsigned flags;char pad4C[0xC];int kind;char pad5C[0xC];unsigned short collided;char pad6A[6];Unit*target;char pad78[0x28];int count;};struct StaticPath{char pad[0x10];Coord coord;};
struct MissileData{char pad[0xC];short skill,level,total,pad12;float milliseconds;char pad18[0x18];int step;unsigned char triggered;};
struct Unit{int type,classId;unsigned id;int mode;MissileData*data;char pad18[0x10];Seed seed;char pad30[8];union{Path*path;StaticPath*fixed;};char pad40[0x48];StatList*stats;char pad90[0x22];unsigned short sound;char padB4[4];Unit*soundTarget;char padC0[0x28];int ownerType,ownerId;char padF0[0x34];unsigned flags,flagsEx;int context;char pad130[0x28];Unit*next;char pad160[0x5D];unsigned char version;};
struct Record_1400DD730{char pad[0x3A];short sub;char pad3C[0xA];short hitSub;char pad48[0x10];short overlay;char pad5A[2];int param[5];int hitPar[12];char padA0[0xC];unsigned hitCalc;char padB0[0x20];unsigned hitFlags;unsigned short result;char padD6[0xF6];};
struct Skill{char pad[0x84];unsigned auraRange;char pad88[0x108];unsigned calc[4];};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
void* GetSkill(unsigned char,int); // 0x000000014006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
Unit* Server(Game*,int,int); // 0x00000001403772D0
// iblis: differs equivalent known gameplay game/unit prefixes and actualpointerresult/full3formals.
int sub_00000001403F17D0(Game*,Unit*); // 0x00000001403F17D0
// iblis: differs actual known collisionintresult andfulltwoformaltypedgameplayview.
int Evaluate(unsigned char,Unit*,unsigned,int,int); // 0x00000001402C1610
// iblis: differs equivalent actual ordinary ownerpointer andunsignedcalc bitrepresentation, fullfiveformals retained.
inline int ClassId(Unit*u){if(!u)return -1;return u->classId;}
// Non-original unsigned low32 ClassId representation preserves nullUINT_MAX conversion to actual intrecordindex.
inline int SkillId(Unit*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->skill;}return 0;}
inline int Level(Unit*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->level;}return 0;}
inline int Frames(const Unit*u){if(u&&u->type==3){const auto*data=u->data;if(!data)return 0;return(int)ceilf(data->milliseconds/40.0f);}return 0;}
inline int Elapsed(const Unit*u){if(u&&u->type==3){const auto*data=u->data;if(!data)return 0;const int frames=Frames(u);return data->total-frames;}return 0;}
inline Unit* Owner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return Server(g,u->ownerType,u->ownerId);}
inline int Dead(Unit*u){if(!u)return 1;if(u->flags&0x10000)return 1;switch(u->type){case 0:if(u->mode==0||u->mode==17)return 1;return 0;case 1:if(u->mode==0||u->mode==12)return 1;return 0;}if(u->flagsEx&0x4000000)return 1;return 0;}
inline int Step(Unit*u){if(u&&u->type==3){auto data=u->data;if(data){auto field=&data->step;if(field)return*field;}}return 0;}
inline void SetStep(Unit*u,int value){if(u&&u->type==3){auto data=u->data;if(data){auto field=&data->step;if(field)*field=value;}}}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->coord.x;default:if(u->path){D2_ASSERT(u->path);return u->path->x;}return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->coord.y;default:if(u->path){D2_ASSERT(u->path);return u->path->y;}return 0;}}
// Non-original two-word publication view keeps the full public64-bit SEED roll result; actual positive-max branch placement retained.
__forceinline unsigned long long Random(Seed*s){unsigned long long value=s->high+0x6AC690C5ull*s->low;s->low=(unsigned)value;s->high=(unsigned)(value>>32);return value;}
__forceinline unsigned Limited(Seed*s,int max){if(max>0){if((max-1)&max)return(unsigned)Random(s)%(unsigned)max;return(unsigned)(Random(s)&(max-1));}return 0;}

struct D2MissileStrc{unsigned flags;Unit*owner;Unit*origin;Unit*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level;char pad44[0x24];int castId;char pad6C[0x2C];};
Unit* Create(Game*,D2MissileStrc*); // 0x0000000140407790
// iblis: differs actualsourceknown gameplay gamepointer; full parameterrecord pointer API.
__declspec(noinline)
// 0x0000000140377260
static Unit** sub_0000000140377260(int nUnitType, Game* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->players[nUnitGUID & 0x7F];
    case 1:
        return &pGame->monsters[nUnitGUID & 0x7F];
    case 2:
        return &pGame->objects[nUnitGUID & 0x7F];
    case 3:
        return &pGame->missiles[nUnitGUID & 0x7F];
    case 4:
        return &pGame->items[nUnitGUID & 0x7F];
    }
    return nullptr;
}


struct RoomEx{char pad[0x50];unsigned flags;};struct Room{char pad[0x18];RoomEx*room;};
Room* UNITS_GetRoom(Unit*); // 0x000000014027EBF0
// iblis: differs equivalent established ordinary room/unit prefix views; actual full single-formal pointer accessor retained.
void UNITS_ChangeAnimMode(Unit*,int); // 0x000000014027F320
struct D2TxtRecord_000000014029C050{char pad[0x98];unsigned frames[8];};
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char,unsigned); // 0x000000014029C050
void Event(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x0000000140336310
// iblis: differs canonical full eight-slot event ABI, equivalent proven game/unit prefixes.
inline Unit* GetServer(Game*g,int type,unsigned id){D2_ASSERT(g);auto head=sub_0000000140377260(type,g,id);if(!head)return nullptr;for(auto u=*head;u;u=u->next)if(u->id==id)return u;return nullptr;}
// Wholeprimary2584/005ABF30, anchoredSrvHit35. Complete exactgeneric hash helper112B copiedasprivate noinline to retain real R8knowledge, no fakeclobbers.
// 0x00000001403FD430
int MISSMODE_SrvHit35_OrbMist(Game*g,Unit*u,Unit*unit){if(unit)return 0;auto object=GetServer(g,2,Step(u));if(!object)return 0;auto room=UNITS_GetRoom(object);if(room)room->room->flags&=~0x400000u;if(object->mode==0){UNITS_ChangeAnimMode(object,1);auto row=sub_000000014029C050(g->version,object->classId);if(row)Event(g,object,1,g->frame+(row->frames[1]>>8),nullptr,0,0,0);}return 1;}
