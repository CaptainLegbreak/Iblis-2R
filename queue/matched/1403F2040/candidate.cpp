#include "D2Assert.h"
#include <emmintrin.h>

// Fixed ordinary missile srvdo table14164D980 slot5; actual Codex005AE520.
extern "C" float __cdecl ceilf(float); // 0x00000001415A72F8
struct D2GameStrc{char gap[0x106];unsigned char version;};
struct D2SeedStrc{unsigned low,high;};
struct MissileData{char gap[0x14];float currentFrame;};
struct D2DynamicPathStrc{unsigned short unused,x,unused4,y;};
struct D2StaticPathStrc{char gap[0x10];int x,y;};
struct D2UnitStrc{int type,classId,id;char gapC[4];MissileData* missileData;char gap18[0x10];D2SeedStrc seed;char gap30[8];union{D2DynamicPathStrc* path;D2StaticPathStrc* staticPath;};char gap40[0x1c];int seqCurrentFrame,seqCurrentFrameCopy;char gap64[0x114];int cachedType,cachedClass,cachedSizeX,cachedSizeY;};
struct Record_1400DD730{char gap[0x1a9];unsigned char subStart,subStop;};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
// iblis: differs same canonical missile record exposed as typed observed byte fields1A9/1AA.
int sub_000000014027E550(D2UnitStrc*); // 0x000000014027E550
int sub_000000014027E600(D2UnitStrc*); // 0x000000014027E600
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
// non-original: intrinsic16B integer rectangle storage view preserves the observed scalar fields without a compiler-generated /GS buffer classification.
struct Grid_1402ACD00{int x,y,width,height;char gap[0x10];unsigned short* cells;};
struct D2ActiveRoomStrc{D2ActiveRoomStrc** adjacent;char gap8[0x30];Grid_1402ACD00* grid;unsigned count;char gap44[0x3C];int x,y,width,height;};
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*,int,int); // 0x000000014029DA80
// iblis: differs full room layout from verified29DA80 definition extended with observed collision-grid pointer38; Room_1402AB0A0 in other callers is a compatible prefix view of this physical room pointer.
using Rect_1402ACD00=__m128i;
typedef D2ActiveRoomStrc Room;typedef __m128i Box;
void sub_00000001402AB610(Room*,Box*,int); // 0x00000001402AB610
void sub_00000001402ACB80(D2ActiveRoomStrc*,int,int,unsigned); // 0x1402ACB80
// 0x1402AC3F0
static __declspec(noinline) void sub_00000001402AC3F0(D2ActiveRoomStrc* room,int x,int y,int mode,unsigned flags){switch(mode){case 1:{auto found=COLLISION_GetRoomBySubTileCoordinates(room,x,y);if(!found)return;auto grid=found->grid;if(!grid)return;auto cells=grid->cells;if(!cells)return;long long row=(y-grid->y)*grid->width;long long column=x-grid->x;cells[row+column]|=(unsigned short)flags;return;}case 2:sub_00000001402ACB80(room,x,y,flags);return;case 3:{Rect_1402ACD00 rect;rect.m128i_i32[0]=x-1;rect.m128i_i32[2]=x+1;rect.m128i_i32[1]=y-1;rect.m128i_i32[3]=y+1;sub_00000001402AB610(room,&rect,flags);return;}default:return;}}

int sub_00000001403F17D0(D2GameStrc*,D2UnitStrc*); // 0x00000001403F17D0
// iblis: differs full93847 movement source463100/currentbasic1 source proves actual int collision result.
inline unsigned ClassId(D2UnitStrc*u){if(!u)return (unsigned)-1;return u->classId;}
inline int GetX(D2UnitStrc*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->staticPath->x; default:return u->path?u->path->x:0;} } 
inline int GetY(D2UnitStrc*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->staticPath->y; default:if(u->path)return u->path->y;return 0;} } 
// non-original: named view of D2R's observed type/class-keyed size cache, preserving both real size getter calls.
inline int UnitSizeX(D2UnitStrc*u){D2_ASSERT(u);if(u->cachedType!=u->type||u->cachedClass!=u->classId){u->cachedType=u->type;u->cachedClass=u->classId;u->cachedSizeX=sub_000000014027E550(u);u->cachedSizeY=sub_000000014027E600(u);}return u->cachedSizeX;}
// Current missile frame is real ceil(float/40), independently established in exact401AE0.
inline int MISSILE_GetCurrentFrame(D2UnitStrc*u){if(u&&u->type==3&&u->missileData)return (int)ceilf(u->missileData->currentFrame/40.0f);return 0;}
inline unsigned long long Roll(D2SeedStrc*s){auto value=0x6AC690C5ull*s->low+s->high;s->high=(unsigned)(value>>32);s->low=(unsigned)value;return value;}
inline unsigned SEED_RollLimitedRandomNumber(D2SeedStrc*s,int max){if(max>0){if((max-1)&max)return (unsigned)Roll(s)%max;return Roll(s)&(max-1);}return 0;}
inline unsigned ITEMS_RollLimitedRandomNumber(D2SeedStrc*s,int max){return SEED_RollLimitedRandomNumber(s,max);}
// non-original: named paired frame-state setter exposes both current D2R scalar publications.
inline void SetFrame(D2UnitStrc*u,int frame){u->seqCurrentFrame=frame<<8;u->seqCurrentFrameCopy=frame<<8;}
inline void SetCollision(D2ActiveRoomStrc*room,int x,int y,int size,unsigned mask){sub_00000001402AC3F0(room,x,y,size,mask);}
// 0x00000001403F2040
int sub_00000001403F2040(D2GameStrc*g,D2UnitStrc*u){
 auto rec=sub_00000001400DD730(g->version,ClassId(u));
 if(!rec)return sub_00000001403F17D0(g,u);
 D2_ASSERT(u);
 int frame=u->seqCurrentFrame>>8;
 int size=UnitSizeX(u);int y=GetY(u);int x=GetX(u);
 SetCollision(UNITS_GetRoom(u),x,y,size,0x40);
 if(frame==rec->subStart-1)SetFrame(u,frame+(int)ITEMS_RollLimitedRandomNumber(&u->seed,rec->subStop-rec->subStart));
 else if(MISSILE_GetCurrentFrame(u)==rec->subStart)SetFrame(u,rec->subStart-3);
 else if(MISSILE_GetCurrentFrame(u)<rec->subStart){frame-=2;if(frame<0)frame=0;SetFrame(u,frame);}
 return sub_00000001403F17D0(g,u);
}

