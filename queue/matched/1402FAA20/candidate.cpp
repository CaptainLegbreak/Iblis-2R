#include <vcruntime_new.h>
// Full RoomTile.cpp837 AddLinkedTileData and828 AllocTileLink; actual modernLink24.
typedef unsigned long long U64;
struct Cache;
struct Coord {int x,y,width,height;};
struct Tile {int sx,sy,x,y;char pad10[8];unsigned flags;char pad1C[4];Cache*cache;int type;char pad2C[4];Tile*next;unsigned pop;unsigned char rgb[3];char unknown3F[9];};
// Exact source D2DrlgPresets.h51 has ONLY int+two pointers. Natural x64 padding4..7
// is zeroed by true value initialization; no invented scalar field.
struct Link {int floor;Tile*tile=0;Link*next=0;};
struct TileGrid {Link*links;char pad8[0xC];int floors;char pad18[0x28];Tile*floorData;};
struct Room {char pad0[0x60];Coord coord;char pad70[0x18];TileGrid*tiles;};
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct Allocator{virtual void Slot0();virtual void*Allocate(U64,U64);};
Cache* sub_00000001402F9CB0(Room*,int,U64); // 0x00000001402F9CB0
Tile* sub_00000001402FA1F0(unsigned char,Room*,Tile**,int,int,U64,Cache*,int); // 0x00000001402FA1F0
Tile* sub_00000001402FA400(unsigned char,Room*,Tile**,int,int,U64,Cache*); // 0x00000001402FA400
void sub_00000001402FA650(unsigned char,Room*,Tile*,U64,int); // 0x00000001402FA650
int sub_00000001402FA360(unsigned char,Room*,Tile*,int,int,U64,Cache*); // 0x00000001402FA360
// iblis: differs true packed64 andtypedTile72/Room prefix independentlyproven submitted2FA1F0/2FA400/fullprimary vslegacyopaquevoid* valueview; all7slots/discardedint retained.
__forceinline int Inside(Coord*c,int x,int y){if(x<c->x)return 0;if(y<c->y)return 0;if(x>=c->width+c->x)return 0;return y<c->height+c->y;}
__forceinline Link* AllocLink(Room*r,int floor){sub_00000001407D0100();auto memory=reinterpret_cast<Allocator*>((char*)&allocator)->Allocate(sizeof(Link),16);auto link=new(memory)Link();link->floor=floor;link->tile=0;link->next=r->tiles->links;r->tiles->links=link;return link;}
__forceinline Tile* Floor(unsigned char v,Room*r,Tile**output,int x,int y,U64 flags,Cache*c){auto grid=r->tiles;Tile*t=&grid->floorData[grid->floors];if(output){t->next=*output;*output=t;}else t->next=0;++grid->floors;sub_00000001402FA360(v,r,t,x,y,flags,c);return t;}
// 0x00000001402FAA20
Tile* sub_00000001402FAA20(unsigned char version,Room*room,int type,U64 packed,int x,int y){
    if((type==11||type==10)&&!Inside(&room->coord,x,y))return 0;
    const int floor=type==0;
    Link*link;
    for(link=room->tiles->links;link;link=link->next){if((link->floor&&floor)||(!link->floor&&!floor))break;}
    if(!link)link=AllocLink(room,floor);
    Cache*cache=sub_00000001402F9CB0(room,type,packed);
    Tile*tile;
    if(type==0)tile=Floor(version,room,&link->tile,x,y,packed,cache);
    else if(type==13)tile=sub_00000001402FA400(version,room,&link->tile,x,y,packed,cache);
    else{sub_00000001402FA1F0(version,room,&link->tile,x,y,packed,cache,type);tile=link->tile;if(type==11||type==10)sub_00000001402FA650(version,room,tile,packed,type);}
    return tile;
}



