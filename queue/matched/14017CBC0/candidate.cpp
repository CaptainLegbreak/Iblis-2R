#include "D2Assert.h"
// Full primary Client GfxUtil/Missile callbacks, validated ClientDo source prefix.
struct Skill {char a[0x14];unsigned flags;char b[0xC];int p1,p2,p3,p4;};
struct Skills {void* first;void* left;void* right;Skill* used;};
struct Object_1401B5340 {unsigned type;int cls,id,mode;void* data;char a18[0x20];void* path;char a40[0xC];unsigned frame,frameCopy,seqSpeed;int currentFrame,frameCount;char a64[0x9C];Skills* skills;char a108[0x24];int owner;char a130[0x8D];unsigned char version;};
using Unit=Object_1401B5340;
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline Skill* Used(Unit*u){D2_ASSERT(u);auto s=u->skills;return s?s->used:nullptr;}
// Complete primary Collisn1728 ResetMaskWithPattern; source-controlled footprint callers prove currentrole and full DWORDmask.
struct Grid{int x,y,width,height;char u10[0x10];unsigned short*cells;};struct Room{Room**adjacent;char u8[0x30];Grid*grid;unsigned count;char u44[0x3c];int x,y,width,height;};
Room* Lookup(Room*,int,int); // 0x140255D60
// iblis: differs same actual Room with known collision-grid pointer38 as submitted29DA80 opaque room identity.
void Cross(Room*,int,int,unsigned); // 0x140264BB0
// iblis: differs same actual Room prefix alias as independently exact cross-cell reset.
struct Rect{int left,top,right,bottom;Rect(int x,int y,int width,int height){left=x-(width>>1);right=left+width-1;top=y-(height>>1);bottom=top+height-1;}};
// non-original geometric value constructor over the same actual four bounds, no extra storage/uses; models actual CreateBoundingBox helper.
void ResetRect(Room*,Rect*,int); // 0x1402636B0
// iblis: differs same actual Room and four-int rectangle physical views as canonical Room_140263330/Rect_140264910; nonconst canonical pointer retained.
// Full ordinary recursive rectangle reset role from primaryCollisn1091/1116, opaque ABI unchanged.
__forceinline void Cell(Room*r,int x,int y,unsigned mask){r=Lookup(r,x,y);if(r){auto grid=r->grid;if(grid&&grid->cells){x-=grid->x;y-=grid->y;y*=grid->width;grid->cells[(long long)y+x]&=static_cast<unsigned short>(~mask);}}}
inline void Big(Room*r,int x,int y,int mask){Rect bounds(x,y,3,3);ResetRect(r,&bounds,mask);}
inline void COLLISION_ResetMaskWithPattern(Room*r,int x,int y,int pattern,int mask){if(r){switch(pattern){case 0:return;case 1:Cross(r,x,y,mask);if(mask)Cell(r,x,y,0x1000);break;case 2:Big(r,x,y,mask);if(mask)Cross(r,x,y,0x1000);break;case 3:Cross(r,x,y,mask);if(mask)Cell(r,x,y,0x2000);break;case 4:Big(r,x,y,mask);if(mask)Cross(r,x,y,0x2000);break;case 5:Cross(r,x,y,mask);break;}}}
struct D2UnitStrc;struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x0000000140237CA0
// Physical same-pointer Unit/Room views retain canonical opaque callee declarations.
// Modern parameter naming shifted: actual stored coordinate pair24/28 is primary Param2/3.
// 0x000000014017CBC0
int MISSILE_SkillDoClearTarget(Unit*u,int id,int level){auto s=Used(u);if(!s)return 0;int x=s->p1,y=s->p2;if(!x||!y)return 0;s->p1=0;s->p2=0;auto room=Lookup(reinterpret_cast<Room*>(UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(u))),x,y);if(!room)return 0;COLLISION_ResetMaskWithPattern(room,x,y,1,0x100);return 1;}
