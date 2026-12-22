extern "C" void* memset(void*,int,unsigned long long);
typedef unsigned long long U64;
// Same field-wise zero initialization as independently matched Grid constructor29DB50; alignment gap is natural padding.
// Non-original defined grouping of the verified constructor leading16-byte value group.
struct GridHeader{int x,y,width,height;};
struct Grid{GridHeader header;int flags;U64*cells;int*rows;Grid():header(),flags(0),cells(nullptr),rows(nullptr){}};
struct Coord{int x,y,width,height;};
struct Tile{char prefix[8];int x,y;void*coord;unsigned flags;char tail[0x2C];};
struct TileGrid{char prefix[0x20];Tile*walls;U64 wallCount;};
struct Info{unsigned flags;int count;Grid indexX,indexY;void*list;};
struct Level{char prefix[0x204];int coordCount;};
struct Room{char prefix[0x60];Coord coord;char gap70[0x18];TileGrid*tiles;Level*level;char gap98[0x10];Info*logical;};
struct Context{Room*room;Grid*index;Grid*types;Grid*walls;Grid*floor;Grid*temporary;int next;unsigned flags;};
Info* sub_00000001402E64B0(Room*); // 0x00000001402E64B0
// iblis: differs this unit uses the type it needs of it
void sub_00000001402E6520(Info*,int); // 0x00000001402E6520
// iblis: differs Info has the same flags0/count4/list58 as canonical List_1402E6520; same2inputs, no private body model.
void sub_00000001402E6980(Room*,Grid*); // 0x00000001402E6980
// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) void sub_00000001402E62A0(Context*,int,int,int); // 0x00000001402E62A0
void sub_00000001402E6B40(Room*,Info*); // 0x00000001402E6B40
void sub_00000001402E6840(Room*); // 0x00000001402E6840
void sub_0000000140301540(U64*,U64); // 0x0000000140301540
void sub_0000000140301BA0(Grid*,int,int); // 0x0000000140301BA0
inline U64 Cell(Grid*g,int x,int y){return g->cells[static_cast<long long>(g->rows[y])+x];}
__forceinline void MarkWall(Room*r,Grid*g){auto p=r->tiles->walls;auto end=p+r->tiles->wallCount;for(;p!=end;++p)if((p->flags&0x1C004)==4)sub_0000000140301540(&g->cells[static_cast<long long>(g->rows[p->y])+p->x],8);}
inline void Fill(Grid*g,int width,int height,U64*cells,int*rows){g->header.width=width;g->header.height=height;g->cells=cells;memset(cells,0,static_cast<long long>(width*height)*sizeof(U64));g->rows=rows;int offset=0;for(int i=0;i<height;++i){g->rows[i]=offset;offset+=width;}g->flags=0;}
inline void Flood(Context*c){const int width=c->room->coord.width,height=c->room->coord.height;for(int y=0;y<=height;++y)for(int x=0;x<=width;++x){if(!(Cell(c->index,x,y)&0x10000000)){++c->next;c->flags=(c->next&0xFFFFFFF)|0x10000000;U64 floor=Cell(c->floor,x,y);if((floor&0x1E0FF00)==0x1E00000 || (floor&static_cast<U64>(-0x80000000ll)))c->flags|=0x20000000;sub_00000001402E62A0(c,x,y,-1);}}}
__forceinline void SetCoord(Room*r){auto p=r->tiles->walls;auto end=p+r->tiles->wallCount;for(;p!=end;++p){int y=p->y+r->coord.y,x=p->x+r->coord.x;if(!r->logical)p->coord=0;else if(r->logical->flags&1)p->coord=0;else{x-=r->coord.x;y-=r->coord.y;p->coord=reinterpret_cast<void*>(Cell(&r->logical->indexY,x,y));}}}
// Full primary DrlgLogic.cpp639, MarkWall331, Flood201, SetCoord400; actual modern Grid/Tile72/Context56 types.
// 0x00000001402E6E70
void sub_00000001402E6E70(Room*room,Grid*types,Grid*floor,Grid*walls){U64 cellPositions[1024];int cellFlags[256];auto level=room->level;auto logical=sub_00000001402E64B0(room);MarkWall(room,walls);logical->flags|=2;sub_0000000140301BA0(&logical->indexX,room->coord.width+1,room->coord.height+1);if(!level->coordCount)level->coordCount=1;const int count=level->coordCount;Grid temp={};Fill(&temp,room->coord.width+1,room->coord.height+1,cellPositions,cellFlags);sub_00000001402E6980(room,&temp);Context context={};context.index=&logical->indexX;context.types=types;context.room=room;context.walls=walls;context.floor=floor;context.temporary=&temp;context.next=count;Flood(&context);temp.cells=0;temp.rows=0;sub_00000001402E6520(logical,context.next-count+1);level->coordCount+=logical->count;sub_00000001402E6B40(room,logical);SetCoord(room);sub_00000001402E6840(room);}


