// Full primary RoomTile.cpp463 InitWallTileData +449 SetTileDataPosition.
typedef unsigned long long U64;
struct Cache;
struct Tile {int screenX,screenY,x,y;char pad10[8];unsigned flags;char pad1C[4];Cache*cache;int type;char pad2C[4];Tile*next;unsigned popFlags;unsigned char red,green,blue;char unknown3F[9];};
// Actual72-byte extent independently proven by matched2EC080, untouched tail has no inferred meaning.
struct TileGrid {char pad0[0x10];int walls;char pad14[0xC];Tile*data;};
struct Room {char pad0[0x60];int x,y;char pad68[0x20];TileGrid*tiles;};
Cache* sub_00000001402F9CB0(Room*,int,U64); // 0x00000001402F9CB0
void sub_00000001402FA0C0(unsigned char,Room*,Tile*,U64,int,int,int); // 0x00000001402FA0C0
// iblis: differs true leading datasetbyte and complete Tile72 prefix from fullprimary and matched2FA360/currentcaller; all7physicalarguments retained, void result canonical.
inline void SetPosition(Tile*t,Room*r,int x,int y){t->x=x-r->x;t->y=y-r->y;y+=1;t->screenX=80*(x-y);t->screenY=(80*(y+x)>>1)+40;}
// 0x00000001402FA1F0
Tile* sub_00000001402FA1F0(unsigned char version,Room*room,Tile**output,int x,int y,U64 packed,Cache*entry,int type){
    TileGrid*grid=room->tiles;Tile*tile=&grid->data[grid->walls];
    if(output){tile->next=*output;*output=tile;}else tile->next=0;
    ++grid->walls;
    SetPosition(tile,room,x,y);
    tile->cache=entry;tile->type=type;tile->flags=0;tile->popFlags=0;tile->green=0xFF;tile->blue=0xFF;tile->red=0xFF;
    sub_00000001402FA0C0(version,room,tile,packed,type,x,y);
    if(type==3){Cache*corner=sub_00000001402F9CB0(room,4,packed);Tile*north=sub_00000001402FA1F0(version,room,output,x,y,packed,corner,4);sub_00000001402FA0C0(version,room,north,packed,4,x,y);}
    return tile;
}
