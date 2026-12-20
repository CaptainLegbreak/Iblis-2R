using U64=unsigned long long;using S64=long long;
extern "C" int abs(int);
#pragma intrinsic(abs)
struct Grid{char prefix[8];int width,height,count;U64*cells;int*rows;};
struct Vertex{int x,y;unsigned char direction;unsigned flags;Vertex*next;};
struct Outdoor{unsigned flags;Grid grids[4];int width,rooms,gridWidth,gridHeight;Vertex*vertex;};
struct Level{char prefix[0x18];Outdoor*out;char gap20[0x1D8];int id;};
void sub_00000001402F3BA0(unsigned char,Level*,int,int,int,int,bool); // 0x1402F3BA0
// iblis: differs fullprimarySpawnEx and multiple completecurrentcaller seven-slot ABI proof, allinputs retained.
int sub_00000001402F55F0(int,int,int,int,int); // 0x1402F55F0
void sub_0000000140301540(U64*,U64); // 0x140301540
extern const int g_0000000141730570[9]={-1,1,-1,0,-1,2,-1,3,-1}; // 0x141730570
extern const int g_0000000141642240[12][2]={{881,957},{882,958},{883,959},{884,960},{885,961},{886,962},{887,963},{888,964},{889,965},{890,966},{891,967},{892,968}}; // 0x141642240
inline int Border(int x,int y,int size){int row=g_0000000141730570[S64(x)+3*S64(y)+4];return g_0000000141642240[row][size-4];}
inline void Diff(Vertex*v,int*x,int*y){*x=v->next->x-v->x;*y=v->next->y-v->y;if(*x<0)*x=-1;else if(*x>0)*x=1;if(*y<0)*y=-1;else if(*y>0)*y=1;}
inline U64*Cell(Grid*g,S64 x,S64 y){return &g->cells[x+g->rows[y]];}
inline void Alter(Grid*g,int x,int y,U64 flags){sub_0000000140301540(Cell(g,x,y),flags);}
inline const int& Maximum(const int&a,const int&b){return a>b?a:b;}
inline void Mark(Level*l){Outdoor*o=l->out;const int x=o->gridWidth-2,y=o->gridHeight-3;Grid*g=&o->grids[2];Alter(g,o->gridWidth-2,o->gridHeight-4,0x400);Alter(g,x,y,0x400);}
// Complete primary OutSiege245..309, DrlgVer293 normalization and provided border tables.
// 0x1403038C0
void sub_00000001403038C0(unsigned char version,Level*level){Outdoor*info=level->out;Vertex*v=info->vertex;Vertex*next=v->next;int size=(level->id==117)+4;do{int dx,dy,nx,ny;Diff(v,&dx,&dy);Diff(next,&nx,&ny);int ax=abs(dx),ay=abs(dy);int x=v->x&~1,y=v->y&~1,nextX=next->x&~1,nextY=next->y&~1;int preset=Border(dx,dy,size);if(!(v->flags&2)){while(x!=nextX||y!=nextY){x+=2*dx;y+=2*dy;sub_00000001402F3BA0(version,level,x,y,preset,-1,false);Alter(&info->grids[2],x,y,1);}}if(v->flags&1){int maxX=v->x<=next->x?next->x:v->x;int markX=(maxX-4*ax)&~1;int maxY=Maximum(v->y,next->y);int markY=(maxY-4*ay)&~1;Alter(&info->grids[2],markX,markY,0x400);Alter(&info->grids[2],markX+2*ax,markY+2*ay,0x400);}int corner=sub_00000001402F55F0(2*dx,2*dy,2*nx,2*ny,size);if(corner){sub_00000001402F3BA0(version,level,nextX,nextY,corner,-1,false);Alter(&info->grids[2],nextX,nextY,1);}v=next;next=next->next;}while(v!=info->vertex);if(level->id==111)Mark(level);}

