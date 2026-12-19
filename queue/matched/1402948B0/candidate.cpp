struct D2ActiveRoomStrc;struct Path{unsigned short pad,x,pad2,y;char pad3[8];int staticX,staticY;};struct D2UnitStrc{int type;char pad[0x34];Path* path;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x14027EBF0
struct Point{int x,y;};
int sub_00000001402AD3C0(D2ActiveRoomStrc*,const Point*,const Point*,unsigned); // 0x1402AD3C0
inline int GetY(D2UnitStrc* unit){switch(unit->type){case 2:case 4:case 5:return unit->path->staticY;default:if(unit->path)return unit->path->y;return 0;}}
inline int GetX(D2UnitStrc* unit){switch(unit->type){case 2:case 4:case 5:return unit->path->staticX;default:if(unit->path)return unit->path->x;return 0;}}
// 0x1402948B0
int sub_00000001402948B0(int x,int y,D2UnitStrc* unit,unsigned mask){auto room=UNITS_GetRoom(unit);int targetY=GetY(unit),targetX=GetX(unit);Point from{x,y};Point target{targetX,targetY};return sub_00000001402AD3C0(room,&from,&target,mask)==0;}
