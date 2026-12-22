// iblis: std:c++17
#include "D2Assert.h"
struct Coordinates{int x,y,width,height,tileX,tileY,tileWidth,tileHeight;};struct Grid{Coordinates coords;unsigned short*mask;};struct TileLibrary;
struct Tile{int width,height,x,y;void*coordList;unsigned flags;TileLibrary*tile;int type;Tile*next;int popFlags;unsigned char red,green,blue,intensity;int popTick;};
void AddTile(Grid*,TileLibrary*,int,int); // 0x00000001402AA6B0
// iblis: differs this unit declares it on its own view of the same types
// Modern actual opaque AddTile order grid,tile,relativeX,relativeY; fullsourceAddTileCollisionFlags role fromCollisn186/279, no callee body/parity/clobber claim.
inline void ToSubtile(int*x,int*y){x[0]*=5;y[0]*=5;}
inline int Inside(Coordinates*c,int x,int y){D2_ASSERT(c);if(x>=c->x&&x<c->x+c->width&&y>=c->y&&y<c->y+c->height)return 1;return 0;}
inline void SetRect(Grid*g,int x,int y,unsigned short flags){if(g&&g->mask){const int width=g->coords.width;const int cappedY=y>0?y:0;const int endY=y+5;const int cappedX=x>0?x:0;const int endX=x+5;int index=width*cappedY;for(int yy=cappedY;yy<endY;++yy){unsigned short*p=&g->mask[index];for(int xx=cappedX;xx<endX;++xx)p[xx]|=flags;index+=width;}}}
// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param3_1402AABA0 { int value; };
// Full primary Collisn.cpp279 with literalInside Dungeon561/SetRect Collisn258; natural72B Tile Win64 source D2DrlgMaps.h33.
// Complete owned611B entry/wholebody has exactly4inputs, no fifthstackread/addressescape and unconditionally callsAddTile (neverSetTile). This is a modern add-only specialization; classic USED remove-flags fifth parameter is absent, not an ignored/fabricated input. Independent allocator471 calls it three times with4actualslots. All4 retained; no dropped-map changes.
// 0x00000001402AABA0
void sub_00000001402AABA0(Grid*g, Grid*adj, Tile*tiles, Param3_1402AABA0 count_p){ int& count = count_p.value;for(int i=0;i<count;++i){int x=tiles[i].x+adj->coords.tileX;int y=tiles[i].y+adj->coords.tileY;ToSubtile(&x,&y);if(Inside(&g->coords,x,y)){const int relX=x-g->coords.x;const int relY=y-g->coords.y;AddTile(g,tiles[i].tile,relX,relY);int flags=0;if(tiles[i].flags&2)flags=16;if(tiles[i].flags&0x40)flags|=1;if(tiles[i].flags&0x80)flags|=4;if(flags)SetRect(g,relX,relY,flags);}}}
