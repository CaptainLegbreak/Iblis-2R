#include "D2Assert.h"
// Complete primaryObjects2091 FliesOnCorpse; source-known Populate6/7 dependency. Full real64-bit ITEMS RNG helper with explicit low32 probability cast.
struct Room;struct Seed{union{struct{unsigned low,high;};unsigned long long value;};};struct Control{Seed seed;};struct Game{char gap[0x21d0];Control*objects;};struct Unit{int type,index,id;unsigned mode;char gap10[0x28];void*path;};struct Coord{int x,y;};
Room* UNITS_GetRoom(Unit*); // 0x000000014027EBF0
// iblis: differs same ordinary Unit and Room livepointer prefixes.
void* AllocUnit(int n1, int n2, int n3, int n4, void* pGame, void* p6, short n7, int n8, int n9, void* p10);   // 0x00000001403767C0
// Inferred modern full10-slot AllocUnit API, primary nine slots + observed trailing nullcontext retained; no omitted setup.
inline unsigned long long Random(Seed*s){unsigned long long n=s->high+0x6AC690C5ull*s->low;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return n;}
inline void GetCoords(Unit*u,Coord*c){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:*c=*(Coord*)((char*)u->path+0x10);break;default:if(u->path){c->x=*(unsigned short*)((char*)u->path+2);c->y=*(unsigned short*)((char*)u->path+6);}else{c->x=0;c->y=0;}break;}}
// 0x0000000140371E30
void OBJECTS_SpawnFliesOnCorpse(Game*g,Unit*object){auto room=UNITS_GetRoom(object);auto control=g->objects;if((unsigned)Random(&control->seed)%100<=70)return;Coord c;GetCoords(object,&c);D2_ASSERT(room);AllocUnit(2, 103, c.x, c.y, (void*)g, (void*)room, 1, 0, 0, nullptr);}
