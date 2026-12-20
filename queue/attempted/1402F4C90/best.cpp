using U64=unsigned long long;using S64=long long;
struct Coord{int x,y,width,height;};struct Seed{unsigned low,high;};
struct Grid{char prefix[8];int width,height,count;U64*cells;int*rows;};
struct Outdoor{unsigned flags;Grid grids[4];int width,rooms,gridWidth,gridHeight;};
struct Level{char prefix[0x18];Outdoor*out;int pad20;Coord coords;char gap34[0x1AC];int type;Seed seed;};
struct Map{int definition,picked;};
Map*sub_00000001402EB300(unsigned char,Level*,int,const Coord*,Seed*); // 0x1402EB300
void sub_00000001402EAF30(unsigned char,Level*,Map*,U64,bool); // 0x1402EAF30
// Full primary OutPlace CreateOutdoorRoomEx contract, including BOTH width/height8 source inputs.
void sub_0000000140300F40(unsigned char,Level*,int,int,int,int,U64,U64,U64,int); // 0x140300F40
inline U64 Cell(Grid*g,S64 x,S64 y){return g->cells[x+g->rows[y]];}
// Full Outdoors.cpp518; dataset first independently established by complete OutdoorGenerate caller.
// 0x1402F4C90
void sub_00000001402F4C90(unsigned char version,Level*level){Outdoor*out=level->out;int levelFlags=0;
switch(level->type){case 2:levelFlags=0x44103;break;case 16:levelFlags=1;break;case 21:levelFlags=4;break;case 22:levelFlags=1;break;case 27:levelFlags=1;break;case 28:levelFlags=1;break;case 30:levelFlags=0x11;break;case 31:levelFlags=0x11;break;}
int posY=level->coords.y;for(int y=0;y<out->gridHeight;++y){int posX=level->coords.x;for(int x=0;x<out->gridWidth;++x){const U64 roomFlags=Cell(&out->grids[1],x,y);const U64 cellFlags=Cell(&out->grids[2],x,y);if(cellFlags&0x200){int id=static_cast<int>(Cell(&out->grids[0],x,y));if(id){Coord coord;coord.x=posX;coord.y=posY;coord.width=0;coord.height=0;Map*map=sub_00000001402EB300(version,level,id,&coord,&level->seed);map->picked=static_cast<int>(cellFlags>>16)&15;sub_00000001402EAF30(version,level,map,roomFlags,false);}}else if(!(cellFlags&0x100)){const U64 entry=Cell(&out->grids[3],x,y);sub_0000000140300F40(version,level,posX,posY,8,8,roomFlags,cellFlags,entry,levelFlags);}posX+=8;}posY+=8;}}
