typedef unsigned long long U64;
// Full primary DrlgLogic.cpp360, actual Layer predicate338 and inclusive Coord448.
struct Grid{char prefix[0x18];U64*cells;int*rows;};
struct Coord{int x,y,width,height;};
struct Tile{char prefix[8];int x,y;void*coord;unsigned flags;char gap1C[0xC];int type;char gap2C[4];Tile*next;char tail38[0x10];};
struct Link{int floor;Tile*tile;Link*next;};
struct TileArray{Tile*data;U64 size,capacity;};
struct RoomTiles{TileArray walls;U64 requestedWalls;};
struct TileGrid{Link*links;char gap8[0x18];RoomTiles tiles;};
struct Room;struct Rooms{Room**data;U64 count;};
struct Room{char prefix[0x10];Rooms near;char gap20[0x40];Coord coord;char gap70[0x18];TileGrid*tiles;};
void sub_0000000140301540(U64*,U64); // 0x0000000140301540
inline int Layer(Tile*t){if((t->flags&0x1C000)!=0x4000)return 0;if(t->type==15)return 0;return !(t->flags&0x800);}
inline int Inside(Coord*c,int x,int y){if(x<c->x)return 0;if(y<c->y)return 0;if(x>c->width+c->x)return 0;return y<=c->height+c->y;}
// Full primary DrlgGrid.cpp166 FlagsPointer boundary.
inline U64* FlagsPointer(Grid*g,int x,int y){return &g->cells[static_cast<long long>(g->rows[y])+x];}
inline void Set(Grid*g,int x,int y){sub_0000000140301540(FlagsPointer(g,x,y),1);}
// 0x00000001402E6980
void sub_00000001402E6980(Room*room,Grid*grid){auto tiles=&room->tiles->tiles;auto tile=tiles->walls.data;auto end=tile+tiles->walls.size;for(;tile!=end;++tile)if(Layer(tile))Set(grid,tile->x,tile->y);auto current=room->near.data;auto last=current+room->near.count;for(;current!=last;++current){auto near=*current;if(near!=room&&near->tiles){for(auto link=near->tiles->links;link;link=link->next){if(!link->floor){for(auto tile=link->tile;tile;tile=tile->next){if(Layer(tile)){const int x=near->coord.x+tile->x,y=near->coord.y+tile->y;if(Inside(&room->coord,x,y))Set(grid,x-room->coord.x,y-room->coord.y);}}}}}}}

