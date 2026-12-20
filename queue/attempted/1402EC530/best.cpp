// Full primary DrlgAnim.cpp50 TestLoadAnimatedRoomTiles, modern 64-bit grid cells.
typedef unsigned long long U64;
struct Tile {int light;unsigned short roof,flags;}; // real D2TileLibraryEntry.h ushort flags6
struct Grid {char prefix[0x18];U64*cells;int*rows;};
struct Tiles {char pad0[0x38];U64 walls;char pad40[0x18];U64 floors;char pad60[0x18];U64 roofs;};
struct Room {char pad0[0x50];unsigned flags;char pad54[0x14];int width,height;char pad70[0x18];Tiles*tiles;char pad90[0x20];void*projects;};
// Complete source D2CMPDecls TileLibraryGetTiles has six inputs, including used maximum40.
// Retain it despite absent setup in current caller; do not infer omitted API input.
int sub_0000000140CA19F0(void**,int,int,int,Tile**,int); // 0x0000000140CA19F0
inline U64 Cell(Grid*g,long long x,long long y){return g->cells[g->rows[y]+x];}
// 0x00000001402EC530
void sub_00000001402EC530(Room*room,Grid*grid,Grid*types,int defaultType,int killX,int killY){
    Tile*entries[40];
    const long long width=(killX==0)+room->width;
    const long long height=(killY==0)+room->height;
    Tiles*tiles=room->tiles;
    for(long long y=0;y<height;++y){
        for(long long x=0;x<width;++x){
            const U64 info=Cell(grid,x,y);
            if(info&0x8000003){
                const int type=types?static_cast<int>(Cell(types,x,y)):defaultType;
                unsigned char style,sequence;
                if(info){style=static_cast<unsigned char>(info>>20)&0x3F;sequence=static_cast<unsigned char>(info>>8);}
                else{style=0;sequence=0;}
                // Non-original early unsigned view of a tile count bounded 0..40 by the complete source API contract.
                const unsigned found=static_cast<unsigned>(sub_0000000140CA19F0(&room->projects,type,style,sequence,entries,40));
                if(found&&(entries[0]->flags&0x100)){
                    if(info&2)tiles->floors+=found-1;
                    else if(info&1)tiles->walls+=found-1;
                    else tiles->roofs+=found-1;
                    room->flags|=0x8000000;
                }
            }
        }
    }
}

