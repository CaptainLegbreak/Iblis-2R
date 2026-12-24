#include "D2Assert.h"
// Moves a unit's collision mask (player 0x100, others 0x80) onto the skill's target tile when it differs from the
// mask its path holds; a pending flag on the skill first sets the unit's 0x54 field to 0x100.
struct Skill{char a0[0x24];int x,y;char a2C[9];unsigned char pending;};
struct D2DynamicPathStrc{char a[0x60];int collision;};
struct D2UnitStrc{int type;char a4[0x34];D2DynamicPathStrc*path;char a40[0x14];int n54;};
struct D2ActiveRoomStrc;
D2ActiveRoomStrc*UNITS_GetRoom(D2UnitStrc*); // 0x14027EBF0
int PATH_GetUnitCollisionPattern(D2UnitStrc*); // 0x14026CF30
struct Room;
void COLLISION_ResetMaskWithPattern(Room*,int,int,int,int); // 0x1402AC750
void sub_000000014006F110(D2UnitStrc*,int,int,int); // 0x14006F110
void sub_00000001401D0EA0(D2UnitStrc*,int,int); // 0x1401D0EA0
__forceinline void SetN54(D2UnitStrc*u,int n){D2_ASSERT(u);u->n54=n;}
__forceinline D2DynamicPathStrc*GetPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
__forceinline int GetCollision(D2DynamicPathStrc*p){if(!p)return 0xFFFF;return p->collision;}
// 0x1401D1810
void sub_00000001401D1810(D2UnitStrc*u,Skill*skill){
    if(skill->pending){SetN54(u,0x100);skill->pending=0;}
    int collision=GetCollision(GetPath(u));
    const int mask=u->type==1?0x100:0x80;
    if(collision!=mask){
        int x=skill->x,y=skill->y;
        int pattern=PATH_GetUnitCollisionPattern(u);
        Room*room=reinterpret_cast<Room*>(UNITS_GetRoom(u));
        COLLISION_ResetMaskWithPattern(room,x,y,pattern,mask);
        sub_000000014006F110(u,x,y,0);
        sub_00000001401D0EA0(u,x,y);
    }
}
