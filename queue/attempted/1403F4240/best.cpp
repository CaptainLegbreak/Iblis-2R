#include "D2Assert.h"
extern "C" int memcmp(const void*,const void*,unsigned long long);
extern "C" float ceilf(float); // 0x00000001415A72F8
extern "C" void* memset(void*,int,unsigned long long);
struct Unit;struct StatList;struct StatRecord;struct Room;
struct Game{char pad0[0x104];unsigned char difficulty;char pad105;unsigned char version;char pad107[0x1D];int expansion;unsigned short flags;char pad12A[0x2106];Unit*players[128];Unit*monsters[128];Unit*objects[128];Unit*items[128];Unit*missiles[128];};
struct Seed{unsigned low,high;};struct Coord{int x,y;};struct Path{unsigned short pad0,x,pad4,y;char pad8[0x40];unsigned flags;};struct StaticPath{char pad[0x10];Coord coord;};
struct MissileData{char pad[0xC];short skill,level,total,pad12;float milliseconds;char pad18[0x18];int step;unsigned char triggered;};
struct Unit{int type,classId;unsigned id;int mode;MissileData*data;char pad18[0x10];Seed seed;char pad30[8];union{Path*path;StaticPath*fixed;};char pad40[0x48];StatList*stats;char pad90[0x22];unsigned short sound;char padB4[4];Unit*soundTarget;char padC0[0x28];int ownerType,ownerId;char padF0[0x34];unsigned flags,flagsEx;int context;char pad130[0x28];Unit*next;char pad160[0x5D];unsigned char version;};
struct Record_1400DD730{char pad[0x3A];short sub;char pad3C[0x1C];short overlay;char pad5A[2];int param[5];char pad70[0x4C];unsigned rangeCalc;char padC0[0x10C];};
struct Skill{char pad[0x84];unsigned auraRange;char pad88[0x108];unsigned calc[4];};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
void* GetSkill(unsigned char,int); // 0x000000014006CD90
Unit* Server(Game*,int,int); // 0x00000001403772D0
// iblis: differs equivalent known gameplay game/unit prefixes and actualpointerresult/full3formals.
int sub_00000001403F17D0(Game*,Unit*); // 0x00000001403F17D0
// iblis: differs actual known collisionintresult andfulltwoformaltypedgameplayview.
int Evaluate(unsigned char,Unit*,unsigned,int,int); // 0x00000001402C1610
// iblis: differs equivalent actual ordinary ownerpointer andunsignedcalc bitrepresentation, fullfiveformals retained.
inline unsigned ClassId(Unit*u){if(!u)return ~0u;return(unsigned)u->classId;}
// Non-original unsigned low32 ClassId representation preserves nullUINT_MAX conversion to actual intrecordindex.
inline int SkillId(Unit*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->skill;}return 0;}
inline int Level(Unit*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->level;}return 0;}
inline int Frames(const Unit*u){if(u&&u->type==3){const auto*data=u->data;if(!data)return 0;return(int)ceilf(data->milliseconds/40.0f);}return 0;}
inline int Elapsed(const Unit*u){if(u&&u->type==3){const auto*data=u->data;if(!data)return 0;const int frames=Frames(u);return data->total-frames;}return 0;}
inline Unit* Owner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return Server(g,u->ownerType,u->ownerId);}
inline int Dead(Unit*u){if(!u)return 1;if(u->flags&0x10000)return 1;switch(u->type){case 0:if(u->mode==0||u->mode==17)return 1;return 0;case 1:if(u->mode==0||u->mode==12)return 1;return 0;}if(u->flagsEx&0x4000000)return 1;return 0;}
inline int Step(Unit*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;auto field=&data->step;if(!field)return 0;return*field;}return 0;}
inline void SetStep(Unit*u,int value){if(u&&u->type==3){auto data=u->data;if(data){auto field=&data->step;if(field)*field=value;}}}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->coord.x;default:if(u->path){D2_ASSERT(u->path);return u->path->x;}return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->coord.y;default:if(u->path){D2_ASSERT(u->path);return u->path->y;}return 0;}}
// Non-original low32 result/scalar-state-publication view of actual SEED LCG; Limited publishes one realstate update before either equivalent power2/modulo arm. Force-inlined where confirmedretail expands the full operation; no alternate state algorithm.
__forceinline unsigned Random(Seed*s){unsigned long long value=0x6AC690C5ull*s->low+s->high;s->low=(unsigned)value;s->high=(unsigned)(value>>32);return(unsigned)value;}
__forceinline unsigned Limited(Seed*s,int max){if(max>0){if((max-1)&max)return Random(s)%(unsigned)max;return Random(s)&(max-1);}return 0;}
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

inline Unit* ServerFull(Game*g,int type,unsigned id){D2_ASSERT(g);auto head=sub_0000000140377260(type,g,id);if(!head)return nullptr;for(auto*u=*head;u;u=u->next)if(u->id==id)return u;return nullptr;}
struct LevelRecord{char pad[0x1F8];int id;};struct RoomEx{char pad[0x90];LevelRecord*level;};struct Room{char pad[0x18];RoomEx*room;};
Room* UNITS_GetRoom(Unit*); // 0x000000014027EBF0
// iblis: differs equivalent actual ordinary unit/room typedpointers.
Room* sub_000000014029DA80(Room*,int,int); // 0x000000014029DA80
// iblis: differs equivalent actual roommembership pointer type.
void SoundUpdate(Unit*); // 0x00000001402AA2B0
// iblis: differs equivalent ordinary unit pointer; actual dirtysoundpublication operation.
int MissileFormula(unsigned char,Unit*,Unit*,unsigned,int,int); // 0x00000001402C1B20
// Fullsource-known modern version/missile/owner/calc/id/level evaluator.
Room* FreeCoordinates(Room*,Coord*,Coord*,int,int,unsigned,int,int,int); // 0x00000001402ACDB0
// Actual source-known COLLISION_GetFreeCoordinatesWithField; modernfull9slots retainallowed-neighbors/search50/final1, no shortenedcall.
int AreaLevel(Game*,int,unsigned char,int); // 0x0000000140334B10
struct Op{Game*game;Unit*object;Unit*player;Seed*seed;unsigned objectId;};
void OpenChest(Op*); // 0x00000001403E7620
struct Pair_1407D2F30{unsigned nKey;int nValue;};struct Table_1407D2F30{Pair_1407D2F30*pEntries;unsigned long long nCount;};
int sub_00000001407D2F30(const Table_1407D2F30*,unsigned); // 0x00000001407D2F30
struct Tables{char pad[0x258];Table_1407D2F30*itemCodes;};struct TableSlot{Tables*tables;void*unused;};extern TableSlot g_tables[4]; // 0x0000000141E14C40
struct ItemGen{Unit*owner;Seed*seed;Game*game;int level,option1;unsigned itemId;int quality,x,y;Room*room;unsigned short flags,gameFlags;int option3,kind;char pad44[0x84];};
Unit* CreateItem(Game*,ItemGen*,int); // 0x000000014032B9C0
// Ordinary source-known itemgeneration API, full actualexplicit0 retained.
inline void AttachSound(Unit*u,unsigned short sound,Unit*target){D2_ASSERT(u);u->sound=sound;u->soundTarget=target;SoundUpdate(u);u->flags|=0x400;}
inline void Coords(Unit*u,Coord*c){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:c->x=u->fixed->coord.x;c->y=u->fixed->coord.y;break;default:if(u->path){c->x=u->path->x;c->y=u->path->y;}else{c->x=0;c->y=0;}break;}}
// Non-original DWORD value equality boundary prevents propagation of the getter predicate into the sourcegeneric coordinate copy; comparison semantics unchanged.
inline unsigned char TriggerValue(Unit*u){const unsigned missile=3;if(u&&memcmp(&u->type,&missile,4)==0){auto data=u->data;if(data){auto field=&data->triggered;if(field)return*field;}}return 0;}
inline void SetTriggerValue(Unit*u,unsigned char value){if(u&&u->type==3){auto data=u->data;if(data){auto field=&data->triggered;if(field)*field=value;}}}
inline Seed* UnitSeed(Unit*u){D2_ASSERT(u);return&u->seed;}
// Complete actual Codex ItemMode.cpp641/00555DA0 plus publicD2MOO6179 FreeSpaceEx operation. Current fullsource addsGame and source-known expansion-dependent itemsize3/1; finalsearch50/one are actual retained modernoperands.
inline Room* FreeSpace(Game*g,Room*room,Coord*coords,Coord*found,unsigned char allow){int size=g->expansion?3:1;int x=coords->x+2,y=coords->y+3;if(sub_000000014029DA80(room,x,y)){found->x=x;found->y=y;}else{found->x=coords->x;found->y=coords->y;}return FreeCoordinates(room,found,coords,size,0x3E01,0x801,allow,50,1);}
inline int ItemIndex(unsigned char version,unsigned code){D2_ASSERT(version>=1&&version<=3);return sub_00000001407D2F30(g_tables[version].tables->itemCodes,code);}
// WholeprimaryMissMode4897/005AF300 +fullsupported459850, table18 Countess chest sound/open/golddrops. Complete realgeneric hash independentlymarked, sourceknownfree-space/itemgeneration helpers; no network/protection body.
// 0x00000001403F4240
int MISSMODE_SrvDo18_TowerChestSpawner(Game*g,Unit*u){const auto* row=sub_00000001400DD730(g->version,(int)ClassId(u));if(!row)return 2;int frame=Frames(u);if(frame==1){auto object=ServerFull(g,2,Step(u));if(object)AttachSound(object,99,nullptr);}int level=Level(u);int id=(int)ClassId(u);unsigned calc=row->rangeCalc;auto owner=Owner(g,u);int range=MissileFormula(g->version,u,owner,calc,id,level);if(frame==range-row->param[0]){int objectId=Step(u);Op op;op.game=g;op.player=nullptr;auto object=ServerFull(g,2,objectId);if(object){op.object=object;op.seed=UnitSeed(object);op.objectId=ClassId(object);OpenChest(&op);}SetTriggerValue(u,1);}if(TriggerValue(u)){int frequency=4*row->param[1];if(frequency<1)frequency=1;if(!(frame%frequency)){Coord coords;Coords(u,&coords);int range=row->param[2];auto seed=UnitSeed(u);coords.x+=(int)Limited(seed,2*range+1)-range;coords.y+=(int)Limited(seed,2*range+1)-range;Coord found;auto room=FreeSpace(g,UNITS_GetRoom(u),&coords,&found,1);if(room){int expansion=g->version!=1;auto difficulty=g->difficulty;int level=room->room->level->id;int itemLevel=AreaLevel(g,level,difficulty,expansion);ItemGen drop={};drop.owner=u;drop.seed=nullptr;drop.game=g;drop.gameFlags=g->flags;drop.itemId=ItemIndex(g->version,0x20646C67);drop.quality=3;drop.x=found.x;drop.y=found.y;drop.room=room;drop.flags=1;drop.kind=2;drop.level=itemLevel;CreateItem(g,&drop,0);}}}return sub_00000001403F17D0(g,u);}
