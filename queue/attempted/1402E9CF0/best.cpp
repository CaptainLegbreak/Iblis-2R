extern "C" void* memset(void*,int,unsigned long long);
// Complete primary Preset.cpp1161 AddPresetRoomMapTiles and1110 FindTombStoneTiles;
// RoomTile1087 LoadInitRoomTiles,1113 CountAll,1249 AllocTileData; Grid457 FillGrid.
typedef unsigned long long U64;
struct Grid {char prefix[8];int width,height,count;char pad14[4];U64*cells;int*rowOffsets;};
struct Coord {int x,y,width,height;};
struct Entry_1402EC080 { U64 data[9]; };
struct Array_1402EC080 {Entry_1402EC080*pData;U64 nSize,nCapacity;};
struct TileGrid {char pad0[0x10];int walls,floors,roofs;char pad1C[4];Array_1402EC080 wall;U64 wallCount;Array_1402EC080 floor;U64 floorCount;Array_1402EC080 roof;U64 roofCount;};
struct PresetRecord {char pad0[0xC];int logicals;char pad10[4];int animate,killEdge,fillBlanks,animSpeed;};
struct File {char pad0[0x1C];int walls,floors;};
struct Map {char pad0[8];PresetRecord*record;File*file;Coord coords;};
struct Point {int x,y;};
struct Maze {int id;char pad4[4];Map*map;char pad10[8];Grid walls[4],types[4],floors[2],cell;char pad1D0[8];Point*tombs;int tombCount;};
struct Level {char pad0[0x1F8];int id;};
struct Room {char pad0[0x40];Maze*maze;char pad48[0x18];Coord coords;char pad70[0x18];TileGrid*tiles;Level*level;};
struct HeapInit_1407D0100;HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
extern char g_0000000141D0B100[]; // 0x0000000141D0B100
struct Allocator {virtual void Slot0();virtual void*Allocate(U64,U64);};
void sub_00000001402EC080(Array_1402EC080*,U64); // 0x00000001402EC080
void sub_00000001402FB7D0(Room*); // 0x00000001402FB7D0
// iblis: differs typed Room prefix is same owner+88 tile pointer used by independently source-known AllocTileGrid; no body/clobber model.
void sub_00000001402FB610(Room*,Grid*,int,int,int); // 0x00000001402FB610
void sub_00000001402FB710(Room*,Grid*,Grid*,int,int); // 0x00000001402FB710
// iblis: differs typed Room/Grid views of verified Owner/Grid same physical fields and all five arguments.
void sub_00000001402EC530(Room*,Grid*,Grid*,int,int,int); // 0x00000001402EC530
void sub_00000001402FB090(unsigned char,Room*,U64,int,int,int,int); // 0x00000001402FB090
void sub_00000001402FB490(unsigned char,Room*,Grid*,Grid*,int,int,int); // 0x00000001402FB490
void sub_00000001402EC6D0(unsigned char,Room*,int,Entry_1402EC080*,int,Grid*,int); // 0x00000001402EC6D0
// Last input is the complete primary AllocAnimationTileGrid's unused zero; retained, not omitted based on absent setup.
void sub_00000001402E6E70(Room*,Grid*,Grid*,Grid*); // 0x00000001402E6E70
void sub_00000001402E71C0(Room*); // 0x00000001402E71C0
// iblis: differs same Scene position60/Level90 physical view, full one-input canonical API retained.
inline U64 Cell(Grid*g,long long x,long long y){return g->cells[g->rowOffsets[y]+x];}
inline void Fill(Grid*g,int w,int h,U64*cells,int*offsets){g->width=w;g->height=h;g->cells=cells;memset(cells,0,sizeof(U64)*static_cast<long long>(w*h));g->rowOffsets=offsets;int offset=0;for(int i=0;i<h;++i){g->rowOffsets[i]=offset;offset+=w;}g->count=0;}
inline void Reset(Grid*g){g->cells=0;g->rowOffsets=0;}
inline void Count(Room*r,Grid*g,int valid,int killX,int killY){
    const long long w=r->coords.width+(killX==0),h=r->coords.height+(killY==0);
    const int px=r->coords.x,py=r->coords.y;auto tiles=r->tiles;
    for(long long y=0;y<h;++y)for(long long x=0;x<w;++x){
        U64 flags=Cell(g,x,y);
        if(flags&1)++tiles->wallCount;
        if(flags&2)++tiles->floorCount;
        else if(valid && x+px>=r->coords.x && y+py>=r->coords.y && x+px<r->coords.width+r->coords.x && y+py<r->coords.height+r->coords.y)++tiles->floorCount;
        if(flags&0x8000000)++tiles->roofCount;
    }
}
inline void AllocTiles(Room*r){auto t=r->tiles;sub_00000001402EC080(&t->floor,t->floorCount);sub_00000001402EC080(&t->wall,t->wallCount);if(!t->roof.nSize)sub_00000001402EC080(&t->roof,t->roofCount);}
inline void Load(unsigned char v,Room*r,Grid*g,Grid*types,int valid,int killX,int killY){
    const long long w=r->coords.width+(killX==0),h=r->coords.height+(killY==0);const int px=r->coords.x,py=r->coords.y;
    for(long long y=0;y<h;++y)for(long long x=0;x<w;++x){U64 flags=Cell(g,x,y);int type=types?static_cast<int>(Cell(types,x,y)):0;sub_00000001402FB090(v,r,flags,type,px+static_cast<int>(x),py+static_cast<int>(y),valid);}
}
inline void Animate(unsigned char v,Room*r,int speed,Grid*walls,Grid*floors,Grid*shadow){auto t=r->tiles;sub_00000001402EC6D0(v,r,speed,t->wall.pData,t->walls,walls,0);sub_00000001402EC6D0(v,r,speed,t->floor.pData,t->floors,floors,0);sub_00000001402EC6D0(v,r,speed,t->roof.pData,t->roofs,shadow,0);}
inline void FindTombs(Room*r){int count=0;auto maze=r->maze;if(maze->tombs)return;sub_00000001407D0100();auto memory=reinterpret_cast<Allocator*>(g_0000000141D0B100)->Allocate(6*sizeof(Point),4);memset(memory,0,6*sizeof(Point));maze->tombs=static_cast<Point*>(memory);
    for(int y=0;y<r->coords.height;++y)for(int x=0;x<r->coords.width;++x){U64 packed=Cell(maze->walls,x,y);unsigned char style=(packed>>20)&0x3F;unsigned char sequence=static_cast<unsigned char>(packed>>8);if(style==10&&sequence>=23&&sequence<=27){if(count<6){int yy=y+r->coords.y;int xx=x+r->coords.x;xx*=5;yy*=5;xx+=2;yy+=2;maze->tombs[count].x=xx;maze->tombs[count].y=yy;++count;}}}maze->tombCount=count;}
// 0x00000001402E9CF0
void sub_00000001402E9CF0(unsigned char v,Room*r){
    sub_00000001402FB7D0(r);auto maze=r->maze;auto map=maze->map;const int animate=map->record->animate;const int fill=map->record->fillBlanks;
    int killX=0,killY=0;if(map->record->killEdge){killX=r->coords.x+r->coords.width==map->coords.x+map->coords.width;killY=r->coords.y+r->coords.height==map->coords.y+map->coords.height;}
    Grid types,info;U64 typeCells[1024];int typeOffsets[256];U64 infoCells[1024];int infoOffsets[256];int special=0;
    switch(maze->id){case 1:case 108:special=1;Fill(&types,r->coords.width+1,r->coords.height+1,typeCells,typeOffsets);Fill(&info,r->coords.width+1,r->coords.height+1,infoCells,infoOffsets);break;}
    const int walls=maze->map->file->walls;const int floors=maze->map->file->floors;
    for(int i=0;i<floors;++i){sub_00000001402FB610(r,&maze->floors[i],i==0&&fill,killX,killY);if(animate)sub_00000001402EC530(r,&maze->floors[i],0,0,killX,killY);}
    for(int i=0;i<walls;++i){sub_00000001402FB710(r,&maze->walls[i],&maze->types[i],killX,killY);Count(r,&maze->walls[i],0,killX,killY);if(animate)sub_00000001402EC530(r,&maze->walls[i],&maze->types[i],0,killX,killY);}
    Count(r,&maze->cell,0,killX,killY);if(animate)sub_00000001402EC530(r,&maze->cell,0,13,killX,killY);
    if(special)Count(r,&info,0,killX,killY);
    AllocTiles(r);
    for(int i=0;i<floors;++i)Load(v,r,&maze->floors[i],0,i==0&&fill,killX,killY);
    for(int i=0;i<walls;++i)sub_00000001402FB490(v,r,&maze->walls[i],&maze->types[i],0,killX,killY);
    Load(v,r,&maze->cell,0,0,killX,killY);
    if(special)Load(v,r,&info,&types,0,killX,killY);
    if(animate)Animate(v,r,maze->map->record->animSpeed,maze->walls,maze->floors,&maze->cell);
    auto t=r->tiles;sub_00000001402EC080(&t->wall,static_cast<long long>(t->walls));sub_00000001402EC080(&t->floor,static_cast<long long>(t->floors));sub_00000001402EC080(&t->roof,static_cast<long long>(t->roofs));
    if(maze->map->record->logicals)sub_00000001402E6E70(r,maze->types,maze->floors,maze->walls);else sub_00000001402E71C0(r);
    if(special){Reset(&types);Reset(&info);}if(r->level->id==17)FindTombs(r);
}

