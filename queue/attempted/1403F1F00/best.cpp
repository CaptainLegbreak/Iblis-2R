// Source identity: fixed missile srvdo table14164D980 slot3, actual Codex005AE480.
// D2R collision mask and path helpers are LTCG inline; ordinary collision tail remains opaque.
#include "D2Assert.h"
struct D2GameStrc;
struct D2DynamicPathStrc { unsigned short unused,x,unused4,y; char gap08[0x98]; int dwVelocity; };
struct D2StaticPathStrc {char gap00[0x10];int x,y;};
struct D2UnitStrc {unsigned dwUnitType;char gap04[0x34];union {D2DynamicPathStrc* pDynamicPath;D2StaticPathStrc* pStaticPath;};};
struct Grid_1402ACD00 {int x,y,width,height;char gap[0x10];unsigned short* cells;};
struct D2ActiveRoomStrc {D2ActiveRoomStrc** adjacent;char gap08[0x30];Grid_1402ACD00* grid;unsigned count;char gap44[0x3c];int x,y,width,height;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
D2ActiveRoomStrc* sub_000000014029DA80(D2ActiveRoomStrc*,int,int); // 0x000000014029DA80
int sub_00000001403F17D0(D2GameStrc*,D2UnitStrc*); // 0x00000001403F17D0
// iblis: differs actual complete missile collision93847 source463100 and table basic1 prove this two-arg int ABI; old void declarations are weak.
inline D2DynamicPathStrc* UnitPath(D2UnitStrc* u){D2_ASSERT(u);D2_ASSERT(u->dwUnitType!=5);return u->pDynamicPath;}
inline int PATH_GetVelocity(D2DynamicPathStrc* p){return p->dwVelocity;}
inline int PATH_GetXPosition(D2DynamicPathStrc* p){D2_ASSERT(p);return p->x;}
inline int PATH_GetYPosition(D2DynamicPathStrc* p){D2_ASSERT(p);return p->y;}
inline int GetX(D2UnitStrc* u){D2_ASSERT(u);switch(u->dwUnitType){case 2:case 4:case 5:return u->pStaticPath->x;default:if(u->pDynamicPath)return PATH_GetXPosition(u->pDynamicPath);return 0;}}
inline int GetY(D2UnitStrc* u){D2_ASSERT(u);switch(u->dwUnitType){case 2:case 4:case 5:return u->pStaticPath->y;default:if(u->pDynamicPath)return PATH_GetYPosition(u->pDynamicPath);return 0;}}
// Same real collision-cell operation as independently exact2AC3F0 case1.
inline void COLLISION_SetMask(D2ActiveRoomStrc* room,int x,int y,unsigned mask){auto found=sub_000000014029DA80(room,x,y);if(!found)return;auto grid=found->grid;if(!grid)return;auto cells=grid->cells;if(!cells)return;long long row=(y-grid->y)*grid->width;long long column=x-grid->x;cells[row+column]|=(unsigned short)mask;}
// 0x00000001403F1F00
int sub_00000001403F1F00(D2GameStrc* game,D2UnitStrc* missile){
 auto path=UnitPath(missile);
 if(path&&PATH_GetVelocity(path))return sub_00000001403F17D0(game,missile);
 int y=GetY(missile);int x=GetX(missile);auto room=UNITS_GetRoom(missile);
 COLLISION_SetMask(room,x,y,0x40);
 return sub_00000001403F17D0(game,missile);
}
