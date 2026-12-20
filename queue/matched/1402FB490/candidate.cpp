// Complete primary RoomTile.cpp1087 LoadInitRoomTiles; precise modern7slots independently confirmed parent2E9CF0 and ownfullflow.
using U64=unsigned long long;
struct Grid{char gap0[0x18];U64*cells;int*rowOffsets;};
struct Rect{int x,y,width,height;};
struct Room{char gap0[0x60];Rect coords;};
void sub_00000001402FB090(unsigned char,Room*,U64,int,int,int,int); // 0x1402FB090
inline U64 Entry(Grid*g,int x,int y){return g->cells[(long long)g->rowOffsets[y]+(long long)x];}
// 0x1402FB490
void DRLGROOMTILE_LoadInitRoomTiles(unsigned char version,Room*r,Grid*grid,Grid*types,int valid,int killX,int killY){int nx=r->coords.width+(killX==0);int ny=r->coords.height+(killY==0);int px=r->coords.x,py=r->coords.y;for(int y=0;y<ny;++y){for(int x=0;x<nx;++x){U64 flags=Entry(grid,x,y);int type=types?(int)Entry(types,x,y):0;sub_00000001402FB090(version,r,flags,type,px+x,py+y,valid);}}}
