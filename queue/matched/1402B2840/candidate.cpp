#include "D2Assert.h"
// Full RoomTile.cpp657 LoadWallWarpTiles +DrlgWarp357 destination-array wrapper.
typedef unsigned long long U64;
struct Cache;
struct Tile {char pad0[8];int x,y;char pad10[8];unsigned flags;char pad1C[0x14];Tile*next;};
struct Entry_1402B26D0 {char pad0[0x2C];int id;char pad30[0x20];int litVersion;unsigned tiles;char pad58[4];unsigned char mode;};
struct Record_1402B26D0 {char pad0[8];Record_1402B26D0*next;char pad10[8];Tile*unselected;Entry_1402B26D0*pEntry;Tile*selected;};
struct Owner_14029E430;
struct Data_14029E430 {int warp[8];}; // full primary DrlgWarp warp[8], returned opaque data prefix
struct Level {char pad0[0x1C8];Owner_14029E430*drlg;char pad1D0[0x28];int id;};
struct Coord {int x,y,width,height;};
struct Room {char pad0[0x60];Coord coord;char pad70[8];Record_1402B26D0*warps;char pad80[0x10];Level*level;};
Data_14029E430* sub_000000014029E430(unsigned char,Owner_14029E430*,int); // 0x000000014029E430
// iblis: differs actual leading datasetbyte from complete modern source-known caller and actual InputCL; canonical legacy void* context is an opaque inferred view, same3physicalarguments.
void sub_00000001402B26D0(unsigned char,Record_1402B26D0*,int); // 0x00000001402B26D0
int sub_00000001402B2770(unsigned char,Room*,int,int,U64,int); // 0x00000001402B2770
Cache* sub_00000001402B1EA0(Room*,int,U64); // 0x00000001402B1EA0
Tile* sub_00000001402B23E0(unsigned char,Room*,Tile**,int,int,U64,Cache*,int); // 0x00000001402B23E0
inline int WarpDestination(unsigned char version,Level*level,unsigned char warp){return sub_000000014029E430(version,level->drlg,level->id)->warp[warp];}
// 0x00000001402B2840
void sub_00000001402B2840(unsigned char version,Room*room,Tile*tile,U64 packed,int type){
    const unsigned char sequence=static_cast<unsigned char>(packed>>8);
    Coord*const coord=&room->coord;
    Record_1402B26D0*warp=room->warps;
    const int destination=WarpDestination(version,room->level,static_cast<unsigned char>((packed>>20)&0x3F));
    while(warp&&warp->pEntry->id!=destination)warp=warp->next;
    D2_ASSERT(warp);
    if(sequence==0||sequence==4){if(!sub_00000001402B2770(version,room,tile->x+coord->x,coord->y+tile->y,packed,type))return;}
    sub_00000001402B26D0(version,warp,type);
    tile->next=warp->unselected;warp->unselected=tile;
    Entry_1402B26D0*record=warp->pEntry;
    D2_ASSERT(record);
    if(record->litVersion){
        const U64 lit=(record->tiles<<8)|packed;
        Cache*cache=sub_00000001402B1EA0(room,type,lit);
        Tile*next=sub_00000001402B23E0(version,room,&warp->selected,tile->x+coord->x,coord->y+tile->y,lit,cache,type);
        if(next)next->flags|=8;
    }
}

