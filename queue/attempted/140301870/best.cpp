// Full primary DrlgGrid.cpp332 AlterFlagsAlongVertexLine, current fixed flag1/op0/width2 specialization.
using U64=unsigned long long;
struct Grid{char gap0[0x18];U64*cells;int*rows;};
struct Vertex{int x,y;char gap8[8];Vertex*next;};
struct Rect{int x,y,width,height;};
void sub_0000000140301540(U64*,U64); // 0x140301540
inline int Inside(Rect*c,int x,int y){if(x<c->x)return 0;if(y<c->y)return 0;if(x>=c->x+c->width)return 0;return y<c->y+c->height;}
inline U64* Cell(Grid*g,int x,int y){return g->cells+(long long)g->rows[y]+(long long)x;}
// Full original six logical slots retained. Ownbody proves retail no incomingflag/op/size reads; native fourthhome is QWORD, actualcells/flag widened64.
// 0x140301870
void DRLGGRID_AlterFlagsAlongVertexLine(Grid*g,Vertex*v,Rect*c,U64 flag,int operation,int size){flag=1;operation=0;size=2;int x=v->x,y=v->y;int dx=v->next->x-x,dy=v->next->y-y;int sx=0,sy=0;if(dx<0){sx=-1;dx=-dx;}else sx=1;if(dy<0){sy=-1;dy=-dy;}else sy=1;int ox=x-c->x,oy=y-c->y;int error=0;if(dx<dy){for(int i=0;i<size;++i)if(Inside(c,x+i,y))sub_0000000140301540(Cell(g,ox+i,oy),flag);for(int j=0;j<dy;++j){y+=sy;error+=dx;if(error>dy){x+=sx;error-=dy;}ox=x-c->x;oy=y-c->y;for(int i=0;i<size;++i)if(Inside(c,x+i,y))sub_0000000140301540(Cell(g,ox+i,oy),flag);}}else{for(int i=0;i<size;++i)if(Inside(c,x,y+i))sub_0000000140301540(Cell(g,ox,oy+i),flag);for(int j=0;j<dx;++j){x+=sx;error+=dy;if(error>dx){y+=sy;error-=dx;}ox=x-c->x;oy=y-c->y;for(int i=0;i<size;++i)if(Inside(c,x,y+i))sub_0000000140301540(Cell(g,ox,oy+i),flag);}}}
