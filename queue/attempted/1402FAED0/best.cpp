// Complete primary RoomTile.cpp958 GetCreateLinkedTileData,806 GetLinked and742 FindLinked.
typedef unsigned long long U64;
struct Room;
struct Coord {int x,y,width,height;};
struct Seed {unsigned low,high;};
struct Tile {char pad0[8];int x,y;char pad10[8];unsigned flags;char pad1C[0xC];int type;char pad2C[4];Tile*next;};
struct Link {int floor;char pad4[4];Tile*tile;Link*next;};
struct Tiles {Link*links;};
struct Room {char pad0[0x10];Room**near;U64 count;char pad20[0x10];Seed seed;char pad38[0x28];Coord coord;char pad70[0x18];Tiles*tiles;};
Tile* sub_00000001402FAA20(unsigned char,Room*,int,U64,int,int); // 0x00000001402FAA20
void sub_00000001402FAC00(unsigned char,Room*,Room*,Tile*,int,U64,int,int); // 0x00000001402FAC00
__forceinline int InsideBorder(Coord*c,int x,int y){if(x<c->x)return 0;if(y<c->y)return 0;if(x>c->width+c->x)return 0;return y<=c->height+c->y;}
__forceinline Tile* Find(Room*room,int floor,int x,int y,U64 packed){
    if(!room->tiles)return 0;
    if(!InsideBorder(&room->coord,x,y))return 0;
    for(Link*link=room->tiles->links;link;link=link->next){
        Tile*tile=link->tile;
        if(link->floor){if(!floor)continue;}else if(floor)continue;
        for(;tile;tile=tile->next){
            if(room->coord.x+tile->x==x&&room->coord.y+tile->y==y){
                if(tile->type!=4&&(tile->type==13||!(packed&0x8000000))){
                    if(!(tile->flags&0x1C000)||((tile->flags>>14)&7)-1==((packed>>18)&3))return tile;
                }
            }
        }
    }
    return 0;
}
__forceinline Tile* GetLinked(int floor,int x,int y,Room**out,Room*room,U64 packed){
    for(U64 i=0;i<room->count;++i){if(room->near[i]!=room){Tile*t=Find(room->near[i],floor,x,y,packed);if(t){*out=room->near[i];return t;}}}*out=0;return 0;
}
// Actual ordinary game seed update, result unused. Modern local addition before manager;
// not present in the classic parent, all arithmetic and two state writes retained.
inline U64 Random(Seed*s){U64 value=static_cast<U64>(s->high)+static_cast<U64>(s->low)*0x6AC690C5u;s->low=static_cast<unsigned>(value);s->high=static_cast<unsigned>(value>>32);return value;}
// 0x00000001402FAED0
void sub_00000001402FAED0(unsigned char version,Room*room,int type,U64 packed,int x,int y){
    Room*linked=0;Tile*tile=GetLinked(type==0,x,y,&linked,room,packed);
    if(tile){Random(&room->seed);sub_00000001402FAC00(version,room,linked,tile,type,packed,x,y);}
    else sub_00000001402FAA20(version,room,type,packed,x,y);
}
