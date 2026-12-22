typedef unsigned long long U64;
// Complete primary OutRoom.cpp240, RoomTile Count/Alloc/Load bodies.
struct Grid{char prefix[8];int width,height,count;char pad14[4];U64*cells;int*rowOffsets;};
struct Coord{int x,y,width,height;};
struct Entry_1402EC080{U64 aData[9];};
struct Array_1402EC080{Entry_1402EC080*pData;U64 nSize,nCapacity;};
// Primary pTiles is a real nested member at TileGrid+20.
struct RoomTiles{Array_1402EC080 wall;U64 wallCount;Array_1402EC080 floor;U64 floorCount;Array_1402EC080 roof;U64 roofCount;};
struct TileGrid{char header[0x10];int walls,floors,roofs;int pad1C;RoomTiles tiles;};
struct Outdoor{Grid types,walls,floor,road;};
struct Room{char pad0[0x40];Outdoor*outdoor;char pad48[0x18];Coord coords;char pad70[0x18];TileGrid*tiles;};
void DRLGROOMTILE_AllocTileGrid(Room*); // 0x00000001402FB7D0
void sub_00000001402EC080(Array_1402EC080*,U64); // 0x00000001402EC080
void DRLGROOMTILE_LoadInitRoomTiles(unsigned char,Room*,Grid*,Grid*,int,int,int); // 0x00000001402FB490
void sub_00000001402FB090(unsigned char,Room*,U64,int,int,int,int); // 0x00000001402FB090
void sub_00000001402E71C0(Room*); // 0x00000001402E71C0
// iblis: differs same position60 Scene prefix; canonical one-input logic API remains opaque.
inline U64 Cell(Grid*g,long long x,long long y){return g->cells[x+g->rowOffsets[y]];}
inline int Entry(Grid*g,long long x,long long y){return static_cast<int>(g->cells[x+g->rowOffsets[y]]);}
__forceinline void CountWarp(Room*r,Grid*flags,Grid*types){const int width=r->coords.width+1,height=r->coords.height+1;auto extra=&r->tiles->tiles;for(int y=0;y<height;++y)for(int x=0;x<width;++x){switch(Entry(types,x,y)){case 3:++extra->wallCount;break;case 10:case 11:if(Cell(flags,x,y)&static_cast<U64>(-0x80000000ll))extra->floorCount+=6;else ++extra->wallCount;break;}}}
__forceinline void Count(Room*r,Grid*g){const int w=r->coords.width+1,h=r->coords.height+1;auto t=&r->tiles->tiles;for(int y=0;y<h;++y)for(int x=0;x<w;++x){U64 flags=Cell(g,x,y);if(flags&1)++t->wallCount;if(flags&2)++t->floorCount;if(flags&0x8000000)++t->roofCount;}}
__forceinline void AllocTiles(Room*r){auto t=&r->tiles->tiles;sub_00000001402EC080(&t->floor,t->floorCount);sub_00000001402EC080(&t->wall,t->wallCount);if(!t->roof.nSize)sub_00000001402EC080(&t->roof,t->roofCount);}
__forceinline void LoadFloor(unsigned char v,Room*r,Grid*g){const int w=r->coords.width+1,h=r->coords.height+1,px=r->coords.x,py=r->coords.y;for(int y=0;y<h;++y)for(int x=0;x<w;++x)sub_00000001402FB090(v,r,Cell(g,x,y),0,px+x,py+y,0);}
// 0x0000000140301230
void sub_0000000140301230(unsigned char v,Room*r){DRLGROOMTILE_AllocTileGrid(r);auto out=r->outdoor;CountWarp(r,&out->walls,&out->types);Count(r,&out->walls);Count(r,&out->floor);AllocTiles(r);DRLGROOMTILE_LoadInitRoomTiles(v,r,&out->walls,&out->types,0,0,0);LoadFloor(v,r,&out->floor);auto t=r->tiles;sub_00000001402EC080(&t->tiles.wall,static_cast<long long>(t->walls));sub_00000001402EC080(&t->tiles.floor,static_cast<long long>(t->floors));sub_00000001402EC080(&t->tiles.roof,static_cast<long long>(t->roofs));sub_00000001402E71C0(r);}




