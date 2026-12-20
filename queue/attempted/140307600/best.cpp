#include <vcruntime_new.h>
// Complete primary Unknown_00681000.cpp175 PlaceRoadVertices + full DrlgVer41 AllocVertex. Exact567 Act1 caller proves (Level*,int road).
using U64=unsigned long long;
struct Seed{unsigned low,high;};
struct Vertex{int x,y;unsigned char direction;unsigned flags;Vertex*next;};
struct Grid{int x,y,width,height,flags;U64*cells;int*rows;};
struct Outdoor{unsigned flags;Grid grids[4];int width,roomDataCount,gridWidth,gridHeight;Vertex*vertex;Vertex*roads[6];Vertex vertices[24];int count;void*roomData;};
struct Level{char p[0x18];Outdoor*out;int unused20;int x,y;char q[0x1B8];Seed seed;};
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
struct Allocator{virtual void Slot0();virtual void*Allocate(U64,U64);};
extern char g_0000000141D0B100[]; // 0x0000000141D0B100
// Non-original aggregate view groups ONLY the two independently supplied adjacent four-int offset arrays. All32source bytes are compared normally.
struct Offsets{int x[4],y[4];};
const Offsets g_0000000141731498={{1,0,-1,0},{0,1,0,-1}}; // 0x0000000141731498
__forceinline unsigned Roll(Seed*s){U64 n=U64(s->low)*0x6AC690C5+s->high;s->low=unsigned(n);s->high=unsigned(n>>32);return unsigned(n);}
__forceinline Vertex*AllocVertex(){sub_00000001407D0100();return new(reinterpret_cast<Allocator*>(g_0000000141D0B100)->Allocate(sizeof(Vertex),16))Vertex();}
// 0x0000000140307600
void sub_0000000140307600(Level*level,int road){
 Outdoor*out=level->out;Vertex*v=out->roads[road];int rand=Roll(&level->seed)&3;
 if(!v)return;
 // Non-original ordinary per-road anchor into the actual 24-element vertex array; four endpoint groups remain within the same backing array.
 Vertex*const endpoints=&out->vertices[road];
 if(endpoints[18].direction!=4){
 Vertex*n=AllocVertex();n->x=endpoints[18].x;n->y=endpoints[18].y;n->next=v;out->roads[road]=n;
 }
 v->x=endpoints[12].x;v->y=endpoints[12].y;
 for(v=v->next;v;v=v->next){
 if(!v->next){
 v->x=endpoints[6].x;v->y=endpoints[6].y;
 Vertex*n=AllocVertex();n->x=endpoints[0].x;n->y=endpoints[0].y;v->next=n;return;
 }
 int offsetX=((Roll(&level->seed)&1)+2)*g_0000000141731498.x[rand];
 int offsetY=((Roll(&level->seed)&1)+2)*g_0000000141731498.y[rand];
 rand=(rand+1)%4;v->x*=8;v->y*=8;
 v->x=level->x+v->x+offsetX+3;v->y=level->y+v->y+offsetY+3;
 }
}
