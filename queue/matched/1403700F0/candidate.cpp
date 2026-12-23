#include "D2Assert.h"
struct Shrine;struct ObjectData{char gap[8];unsigned char interact;char gap9[7];Shrine*shrine;};
struct Seed{unsigned low,high;};
struct Unit{unsigned type;int classId,id;unsigned mode;ObjectData*data;char gap18[0x10];Seed seed;};
struct Game{char gap[0x106];unsigned char version;char gap107[0x69];unsigned frame;};
struct Level{char gap[0x1f8];int id;};struct RoomEx{char gap[0x90];Level*level;};struct Room{char gap[0x18];RoomEx*ex;};
struct ObjectRecord{char gap[0x98];unsigned frames[8];char gapB8[0x77];unsigned char lockable;char gap130[0xc];int selection;};
struct Region{Seed seed;};struct Op{Game*game;Unit*object;Room*room;Region*region;ObjectRecord*record;int x,y;};
__forceinline int LevelId(Room*r){if(!r)return 0;return r->ex->level->id;}
__forceinline ObjectData* Data(Unit*u){D2_ASSERT(u);if(u->type==2)return u->data;D2_ASSERT(false);return nullptr;}
// Full forward ordinary game seed transition only; complete public limited-range API retained.
__forceinline unsigned long long Random(Seed*s){unsigned long long v=s->high+0x6AC690C5ull*s->low;s->low=(unsigned)v;s->high=(unsigned)(v>>32);return v;}
__forceinline unsigned Limited(Seed*s,int max){if(max<=0)return 0;unsigned v=(unsigned)Random(s);if((max&(max-1))==0)return v&(max-1);return v%max;}
__forceinline unsigned Range(Seed*s,int min,int max){return Limited(s,max-min)+min;}
struct Act{int town;char gap4[0x88];};struct Tables{char gap[0x100];Act*acts;};struct D2DataTablesSlotStrc{Tables*t;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs same actual sixteen-byte bank slots and Act table pointer100; no flags/settings modifications.
unsigned char DATATBLS_GetActFromLevel(unsigned char,int); // 0x00000001402593D0
void Block(Unit*,Room*,int,int); // 0x000000014027EAC0
// iblis: differs same ordinary Unit/Room identities and all four real collision slots.
void Event(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x0000000140336310
// iblis: differs equivalent actual game/unit prefix; complete eight modern event slots retained.
__forceinline int Town(unsigned char version,unsigned char act){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].t->acts[act].town;}
// Full primary Objects.cpp1077; source-anchored Init table11 and known ordinary bank/event/collision dependencies.
// 0x00000001403700F0
void OBJECTS_InitFunction11_Portal(Op*op){auto act=DATATBLS_GetActFromLevel(op->game->version,LevelId(op->room));int town=Town(op->game->version,act);D2_ASSERT(town<=255);Data(op->object)->interact=(unsigned char)town;auto object=op->object;if(object&&object->mode==1){Block(op->object,op->room,op->x,op->y);Event(op->game,op->object,1,op->game->frame+(op->record->frames[1]>>8)+1,nullptr,0,0,0);}}
