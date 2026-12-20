// Full primary RoomTile.cpp541 InitShadowTileData and449 SetTileDataPosition.
// Fresh-owner new source packet: actual Coord subobject and complete SetPosition
// already independently validated by FIRSTBODY363 InitWall2FA1F0.
typedef unsigned long long U64;
struct Cache;
struct Coord {int x,y,width,height;};
struct Tile {int screenX,screenY,x,y;char pad10[8];unsigned flags;char pad1C[4];Cache*cache;int type;char pad2C[4];Tile*next;unsigned popFlags;unsigned char red,green,blue;char unknown3F[9];};
struct TileGrid {char pad0[0x18];int shadows;char pad1C[0x44];Tile*data;};
struct Room {char pad0[0x60];Coord coord;char pad70[0x18];TileGrid*tiles;};
void sub_00000001402FA0C0(unsigned char,Room*,Tile*,U64,int,int,int); // 0x00000001402FA0C0
// iblis: differs actual datasetbyte and Tile72 physical prefix proved by matched2FA360 +submitted2FA1F0/fullprimary; all7slots/voidresult retained.
inline void SetPosition(Tile*t,Room*r,int x,int y){t->x=x-r->coord.x;t->y=y-r->coord.y;y+=1;t->screenX=80*(x-y);t->screenY=(80*(y+x)>>1)+40;}
// 0x00000001402FA400
Tile* sub_00000001402FA400(unsigned char version,Room*room,Tile**output,int x,int y,U64 packed,Cache*entry){
    TileGrid*grid=room->tiles;Tile*tile=&grid->data[grid->shadows];
    if(output){tile->next=*output;*output=tile;}else tile->next=0;
    ++grid->shadows;
    SetPosition(tile,room,x,y);
    tile->cache=entry;tile->type=13;tile->flags=0;tile->popFlags=0;tile->green=0xFF;tile->blue=0xFF;tile->red=0xFF;
    sub_00000001402FA0C0(version,room,tile,packed,13,x,y);
    return tile;
}
