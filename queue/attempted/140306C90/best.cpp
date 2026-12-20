// Complete primary Unknown_006808F0.cpp32/60/79/113 road-neighborhood algorithm; current64bitcells.
using U64=unsigned long long;
struct Grid{char gap0[0x18];U64*cells;int*rows;};
struct Outdoor{char gap0[0x50];Grid floor,road;};
struct Rect{int x,y,width,height;};
struct Room{char gap0[0x40];Outdoor*out;char gap48[0x18];Rect coords;};
void sub_0000000140301530(char*,long long); // 0x140301530
__forceinline U64 Get(Grid*g,int x,int y){return g->cells[(long long)g->rows[y]+(long long)x];}
__forceinline int Pattern(U64 f[3][3]){if(!f[1][1])return 0;int c=0;if(f[2][2])++c;c<<=1;if(f[2][1])++c;c<<=1;if(f[2][0])++c;c<<=1;if(f[1][2])++c;c<<=1;if(f[1][0])++c;c<<=1;if(f[0][2])++c;c<<=1;if(f[0][1])++c;c<<=1;if(f[0][0])++c;return c;}
__forceinline void Read(Grid*g,U64 f[3][3],int x,int y){f[0][2]=Get(g,x-1,y-1);f[0][1]=Get(g,x-1,y);f[0][0]=Get(g,x-1,y+1);f[1][2]=Get(g,x,y-1);f[2][2]=Get(g,x+1,y-1);f[1][1]=Get(g,x,y);f[2][1]=Get(g,x+1,y);f[1][0]=Get(g,x,y+1);f[2][0]=Get(g,x+1,y+1);}
__forceinline void Shift(Grid*g,U64 f[3][3],int x,int y){f[0][0]=f[0][1];f[0][1]=f[0][2];f[0][2]=f[1][0];f[1][0]=f[1][1];f[1][1]=f[1][2];f[1][2]=f[2][0];f[2][0]=f[2][1];f[2][1]=f[2][2];f[0][2]=Get(g,x-1,y-1);f[1][2]=Get(g,x,y-1);f[2][2]=Get(g,x+1,y-1);}

static const unsigned char gRoadPatternCodes[256] = {
    0, 0, 16, 16, 0, 0, 16, 16, 14, 14, 6, 19, 14, 14, 6, 19,
    15, 15, 5, 5, 15, 15, 21, 21, 8, 8, 10, 38, 8, 8, 40, 20,
    0, 0, 16, 16, 0, 0, 16, 16, 14, 14, 6, 19, 14, 14, 6, 19,
    15, 15, 5, 5, 15, 15, 21, 21, 8, 8, 10, 38, 8, 8, 40, 20,
    13, 13, 7, 7, 13, 13, 13, 7, 4, 4, 11, 37, 4, 4, 11, 43,
    3, 3, 12, 12, 3, 3, 39, 39, 9, 9, 2, 43, 9, 9, 44, 26,
    13, 13, 7, 7, 13, 13, 13, 7, 23, 23, 41, 17, 23, 23, 41, 17,
    3, 3, 12, 12, 3, 3, 39, 39, 42, 42, 46, 42, 42, 42, 33, 31,
    0, 0, 16, 16, 0, 0, 16, 16, 14, 14, 6, 19, 14, 14, 6, 19,
    15, 15, 5, 5, 15, 15, 21, 21, 8, 8, 10, 38, 8, 8, 35, 20,
    0, 0, 16, 16, 0, 0, 16, 16, 14, 14, 6, 19, 14, 14, 6, 19,
    15, 15, 5, 5, 15, 15, 21, 21, 8, 8, 10, 38, 8, 8, 40, 20,
    13, 13, 7, 7, 13, 13, 13, 7, 4, 4, 11, 37, 4, 4, 11, 37,
    18, 18, 35, 35, 18, 18, 22, 22, 36, 36, 45, 34, 36, 36, 28, 29,
    13, 13, 7, 7, 13, 13, 13, 7, 23, 23, 41, 17, 23, 23, 41, 17,
    18, 18, 35, 35, 18, 18, 22, 22, 24, 24, 25, 32, 24, 24, 30, 1
};
// 0x140306C90
void DRLGOUTDOORS_PlaceRoadTiles(Room*r){auto out=r->out;for(int x=1;x<=r->coords.width+1;++x){U64 flags[3][3];int y=r->coords.height+1;Read(&out->road,flags,x,y);for(;y>=1;--y){int pattern=Pattern(flags);if(pattern){unsigned char code=gRoadPatternCodes[pattern];if(code){U64 value=(U64(code)<<8)|0x82;auto cell=out->floor.cells+(long long)out->floor.rows[y-1]+(long long)(x-1);sub_0000000140301530(reinterpret_cast<char*>(cell),(long long)value);}}if(y>1)Shift(&out->road,flags,x,y-1);}}}
