typedef unsigned long long U64;
struct Grid{char prefix[0x18];U64*cells;int*rows;};
struct Coord{int x,y,width,height;};struct Room{char prefix[0x60];Coord coord;};
struct Context{Room*room;Grid*index;Grid*types;Grid*walls;Grid*floor;Grid*temporary;int next;unsigned flags;};
struct Point{int x,y;};
extern "C" const int gLogicTileFlags[26]={23,0,5,21,17,15,3,0,9,7,39,0,0,5,3,31,31,31,31,31,31,31,31,31,31,0}; // 0x000000014172EC60
extern "C" const Point gLogicDirections[4]={{1,0},{0,1},{-1,0},{0,-1}}; // 0x000000014172ECC8
extern "C" const int gLogicTileIndex[20]={-1,0,1,2,2,0,1,3,0,1,0,1,4,-1,4,0,0,0,0,0}; // 0x000000014172ECF0
void sub_0000000140301540(U64*,U64); // 0x0000000140301540
void sub_00000001407D0360(const char*,...); // 0x00000001407D0360
// iblis: differs earlier fixed one-string view is a weak declaration from a no-format-argument caller; this actual literal has two integer conversions and native EDX/R8 carry those values. Reporter remains opaque.
inline U64* CellPointer(Grid*g,long long x,long long y){return &g->cells[static_cast<long long>(g->rows[y])+x];}
inline int Entry(Grid*g,long long x,long long y){return static_cast<int>(*CellPointer(g,x,y));}
inline void Set(Grid*g,int x,int y,unsigned flags){sub_0000000140301540(CellPointer(g,x,y),flags);}
inline int Inside(Coord*c,int x,int y){if(x<c->x)return 0;if(y<c->y)return 0;if(x>c->width+c->x)return 0;return y<=c->height+c->y;}
// Complete primary DrlgLogic.cpp134..198; actual modern negative-index report and low-byte temporary-flag view retained.
// 0x00000001402E62A0
void sub_00000001402E62A0(Context*c,int x,int y,int direction){while(Inside(&c->room->coord,x+c->room->coord.x,y+c->room->coord.y)){auto destination=CellPointer(c->index,x,y);if(static_cast<unsigned>(*destination)&0x10000000)return; // source processedbit28
if(!static_cast<unsigned char>(*CellPointer(c->temporary,x,y))){sub_0000000140301540(destination,c->flags);for(int i=0;i<4;++i)sub_00000001402E62A0(c,x+gLogicDirections[i].x,y+gLogicDirections[i].y,i);return;}
int index=0;if(c->types&&c->types->cells)index=Entry(c->types,x,y);long long group=gLogicTileIndex[index];if(group<0){sub_00000001407D0360("sFillLocation() - Attempt to access out of bounds index %i, ptRoomInfo->nIdCurr = %i",static_cast<int>(group),c->next);return;}const int flags=gLogicTileFlags[static_cast<long long>(direction)+5*group+1];if(flags&1)sub_0000000140301540(destination,c->flags);if((flags&2)&&direction!=2)sub_00000001402E62A0(c,x+1,y,0);if((flags&4)&&direction!=3)sub_00000001402E62A0(c,x,y+1,1);if((flags&8)&&direction!=0)sub_00000001402E62A0(c,x-1,y,2);if((flags&16)&&direction!=1)sub_00000001402E62A0(c,x,y-1,3);if(!(flags&32))return;++y;++x;direction=-1;}}

