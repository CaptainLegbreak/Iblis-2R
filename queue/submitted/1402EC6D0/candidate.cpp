// iblis: std:c++17
// Complete DrlgAnim135 hierarchy; modern six-variable specialization retains generic unused0.
#include <vcruntime_new.h>
#include "D2Assert.h"
typedef unsigned long long U64;
struct Cache {int light;unsigned short roof,flags;char gap8[24];int rarity;};
struct Coord{int x,y,width,height;};
struct Tile{int screenX,screenY,x,y;char p10[8];unsigned flags;char p1C[4];Cache*cache;int type;char p2C[4];Tile*next;unsigned popFlags;unsigned char red,green,blue;char unknown3F[9];};
struct Anim{Tile**data;unsigned frames;int current,speed;Anim*next;};
template<class T>struct Array{T*data;U64 size,capacity;};
struct TileGrid{char p0[8];Anim*animation;int walls,floors,shadows;Array<Tile>wall;U64 wallExtra;Array<Tile>floor;U64 floorExtra;Array<Tile>roof;U64 roofExtra;};
struct Project;
struct Room{char p0[96];Coord coord;char p70[24];TileGrid*tiles;char p90[32];Project*projects[32];};
struct Grid{Coord dims;int count;U64*cells;int*rows;};
struct Allocator; struct AllocatorTable{void*slot0;void*(*allocate)(Allocator*,U64,U64);};struct Allocator{AllocatorTable*table;}; // labelled physical view of known heap virtual allocation slot8
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x1407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
void sub_00000001402FA0C0(unsigned char,Room*,Tile*,U64,int,int,int); // 0x1402FA0C0
// iblis: differs verified Tile72/full seven-slot physical view.
Tile* sub_00000001402FA1F0(unsigned char,Room*,Tile**,int,int,U64,Cache*,int); // 0x1402FA1F0
struct Room_1402FA360;
struct Info_1402FA360;
int sub_00000001402FA360(unsigned char,Room_1402FA360*,Info_1402FA360*,int,int,void*,void*); // 0x1402FA360
int sub_0000000140CA19F0(Project**,int,int,int,Cache**); // 0x140CA19F0
// iblis: differs whole current lookup embeds40, actual five variable inputs; full generic six-source contract retained by that specialization.
inline void Unpack(U64 packed,unsigned char&style,unsigned char&seq){if(packed){style=(packed>>20)&63;seq=static_cast<unsigned char>(packed>>8);}else{style=0;seq=0;}}
inline void Position(Tile*t,Room*r,int x,int y){t->x=x-r->coord.x;t->y=y-r->coord.y;++y;t->screenX=80*(x-y);t->screenY=(80*(y+x)>>1)+40;}
__forceinline Tile* Shadow(unsigned char v,Room*r,int x,int y,U64 p,Cache*c){TileGrid*g=r->tiles;Tile*t=&g->roof.data[g->shadows];t->next=0;++g->shadows;Position(t,r,x,y);t->cache=c;t->type=13;t->flags=0;t->popFlags=0;t->green=255;t->blue=255;t->red=255;sub_00000001402FA0C0(v,r,t,p,13,x,y);return t;}
__forceinline Tile* Floor(unsigned char v,Room*r,int x,int y,U64 p,Cache*const&c){TileGrid*g=r->tiles;Tile*t=&g->floor.data[g->floors];t->next=0;++g->floors;sub_00000001402FA360(v,reinterpret_cast<Room_1402FA360*>(r),reinterpret_cast<Info_1402FA360*>(t),x,y,reinterpret_cast<void*>(p),c);return t;}
__forceinline void AllocAnimation(unsigned char v,Room*r,int speed,Tile*tiles,int count,Grid*grids,int unused){
(void)unused;if(!tiles)return;if(!speed)speed=80;Cache*entries[40];
for(int i=0;i<count;++i){Tile&cur=tiles[i];if(cur.cache&&(cur.cache->flags&0x100)){
int layer=int((cur.flags&0x1C000)>>14)-1;Grid*g=&grids[layer];U64 packed=g->cells[static_cast<__int64>(cur.x)+static_cast<__int64>(g->rows[cur.y])];
unsigned char style=packed?(packed>>20)&63:0;unsigned char seq=packed?static_cast<unsigned char>(packed>>8):0;
unsigned frames=sub_0000000140CA19F0(r->projects,cur.type,style,seq,entries);
sub_00000001407D0100();void*mem=reinterpret_cast<Allocator*>(&allocator)->table->allocate(reinterpret_cast<Allocator*>(&allocator),sizeof(Anim),16);Anim*node=::new(mem)Anim();node->frames=frames;node->current=0;
sub_00000001407D0100();void*array=reinterpret_cast<Allocator*>(&allocator)->table->allocate(reinterpret_cast<Allocator*>(&allocator),U64(frames)*8,8);node->data=::new(array)Tile*[frames]();node->speed=speed;node->next=r->tiles->animation;r->tiles->animation=node;
unsigned e;for(e=0;e<frames;++e)if(entries[e]->rarity==0)break;D2_ASSERT(e<frames);cur.cache=entries[e];node->data[0]=&cur;
int x=r->coord.x+cur.x;int y=r->coord.y+cur.y;
for(unsigned rarity=1;rarity<frames;++rarity){unsigned entry;for(entry=0;entry<frames;++entry)if(entries[entry]->rarity==rarity)break;D2_ASSERT(entry<frames);Tile*n;if(cur.type!=0){if(cur.type!=13)n=sub_00000001402FA1F0(v,r,0,x,y,packed,entries[entry],cur.type);else n=Shadow(v,r,x,y,packed,entries[entry]);}else n=Floor(v,r,x,y,packed,entries[entry]);node->data[rarity]=n;n->flags|=8;}
}}
}
// 0x1402EC6D0
void sub_00000001402EC6D0(unsigned char v,Room*r,int speed,Tile*tiles,int count,Grid*grids){AllocAnimation(v,r,speed,tiles,count,grids,0);}


