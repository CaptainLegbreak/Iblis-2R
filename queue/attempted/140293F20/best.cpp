struct DynamicPath{unsigned short xFraction,x,yFraction,y;};struct StaticPath{char pad[0x10];int x,y;};
struct D2UnitStrc{int dwUnitType;unsigned dwClassId,dwUnitId;char padC[0x2c];union{DynamicPath*dynamic;StaticPath*fixed;};};
inline int X(D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->fixed->x;default:return u->dynamic?u->dynamic->x:0;}}
inline int Y(D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->fixed->y;default:return u->dynamic?u->dynamic->y:0;}}
struct Point{int x,y;};
struct Locator{Point point;unsigned char kind;Locator(int x,int y):point{x,y},kind(1){}};
// non-original: ordinary entry wrapper models the constructor ABI without overloaded constructor symbol ambiguity.
// 0x0000000140293F20
Locator* sub_0000000140293F20(Locator*self,D2UnitStrc*unit,bool coordinates){self->point={0,0};self->kind=0;if(unit){if(coordinates){int x=X(unit);int y=Y(unit);*self=Locator(x,y);}else{self->point.x=unit->dwUnitId;self->point.y=unit->dwUnitType;self->kind=2;}}return self;}
