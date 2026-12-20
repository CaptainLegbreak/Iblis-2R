#include "D2Assert.h"
extern "C" void* memcpy(void*,const void*,unsigned long long);
extern "C" void* memset(void*,int,unsigned long long);
struct Coordinates{int x,y,width,height,tileX,tileY,tileWidth,tileHeight;};struct Grid{Coordinates coords;unsigned short*mask;};struct Tile;
// Modern tile-category groups preserve known data/count fields at0/8 and32-byte stride. Remaining fields opaque/unaccessed, not a claimed container implementation.
struct TileGroup{Tile*data;int count;char unknown[0x14];};struct RoomTiles{TileGroup walls,floors,roofs;};
struct Room{Room**adjacent;RoomTiles*tiles;char a10[0x28];Grid*grid;int adjacentCount;char a44[0x3C];Coordinates coords;};
struct Allocator{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
extern char g_0000000141D0B100[]; // 0x0000000141D0B100
void sub_00000001407D0100(); // 0x00000001407D0100
void ApplyTiles(Grid*,Grid*,Tile*,int); // 0x00000001402AABA0
// Full owned611B sourcecorroborated ABI audit inmodern-2AABA0-four-input-ABI.md: current add-only specialization has4inputs; classic USED fifthremoveFlag branch absent. No dropped-argument map or unusedformal workaround.
inline void GetCoords(Room*r,Coordinates*c){D2_ASSERT(c);if(!r){memset(c,0,sizeof(*c));return;}memcpy(c,&r->coords,sizeof(*c));}
inline void SetGrid(Room*r,Grid*g){D2_ASSERT(r);r->grid=g;}
inline void GetAdjacent(Room*r,Room***out,int*count){D2_ASSERT(r);*count=r->adjacentCount;*out=r->adjacent;}
inline Grid* GetGrid(Room*r){D2_ASSERT(r);return r->grid;}
inline Tile* Floor(Room*r,int*count){if(r&&r->tiles){*count=r->tiles->floors.count;return r->tiles->floors.data;}*count=0;return nullptr;}
inline Tile* Wall(Room*r,int*count){D2_ASSERT(r);*count=r->tiles->walls.count;return r->tiles->walls.data;}
inline Tile* Roof(Room*r,int*count){D2_ASSERT(r);*count=r->tiles->roofs.count;return r->tiles->roofs.data;}
inline void* AllocateZeroed(unsigned long long bytes){sub_00000001407D0100();auto p=reinterpret_cast<Allocator*>(g_0000000141D0B100)->Allocate(bytes,1);memset(p,0,bytes);return p;}
// Full primary Common/COLLISN/Collisn.cpp336; Dungeon266/279/288/303/317/675 accessor bodies. Modern source target explicitly zeroes allocation twice over fullcomputedrange, unlike classic secondclear cells-only; both observed real zeroing calls retained. Size uses independentlysignextended32bit cellCount/height like currentallocation arithmetic. Allinputs retained: currentoneRoom API replaces classicpoolinput through establishedglobalallocator.
// 0x00000001402AAEC0
void sub_00000001402AAEC0(Room*r){if(!r)return;Coordinates coords;GetCoords(r,&coords);const int cells=coords.width*coords.height;unsigned long long bytes=sizeof(Grid)+sizeof(unsigned short)*(static_cast<long long>(cells)+2*static_cast<long long>(coords.height));auto grid=static_cast<Grid*>(AllocateZeroed(bytes));memset(grid,0,bytes);grid->coords=coords;SetGrid(r,grid);grid->mask=reinterpret_cast<unsigned short*>(grid+1);Room**rooms;int adjacentCount;GetAdjacent(r,&rooms,&adjacentCount);Room**cursor=rooms;for(int i=0;i<adjacentCount;++i,++cursor){Grid*other=GetGrid(*cursor);int tiles;Tile*data=Floor(*cursor,&tiles);ApplyTiles(grid,other,data,tiles);data=Wall(*cursor,&tiles);ApplyTiles(grid,other,data,tiles);data=Roof(*cursor,&tiles);ApplyTiles(grid,other,data,tiles);}}

// Non-original equivalent forward cursor over the same adjacent-room range; count remains signed32, repeated element reads remain after each opaque tile call.
