// Fixed ordinary missile srvdo table14164D980 slot5; actual Codex005AE520.
#include "D2Assert.h"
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
void sub_00000001402AC3F0(D2ActiveRoomStrc*,int,int,int,unsigned); // 0x00000001402AC3F0
int sub_00000001403F17D0(D2GameStrc*,D2UnitStrc*); // 0x00000001403F17D0
// iblis: differs full93847 movement source463100/currentbasic1 source proves actual int collision result.
inline int ClassId(D2UnitStrc*u){if(!u)return -1;return u->classId;}
inline int GetX(D2UnitStrc*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:return u->path?u->path->x:0;}}
inline int GetY(D2UnitStrc*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:return u->path?u->path->y:0;}}
// non-original: named view of D2R's observed type/class-keyed size cache, preserving both real size getter calls.
inline int UnitSizeX(D2UnitStrc*u){D2_ASSERT(u);if(u->cachedType!=u->type||u->cachedClass!=u->classId){u->cachedType=u->type;u->cachedClass=u->classId;u->cachedSizeX=sub_000000014027E550(u);u->cachedSizeY=sub_000000014027E600(u);}return u->cachedSizeX;}
// Current missile frame is real ceil(float/40), independently established in exact401AE0.
inline int MISSILE_GetCurrentFrame(D2UnitStrc*u){if(u&&u->type==3&&u->missileData)return (int)ceilf(u->missileData->currentFrame/40.0f);return 0;}
inline unsigned long long Roll(D2SeedStrc*s){auto value=0x6AC690C5ull*s->low+s->high;s->high=(unsigned)(value>>32);s->low=(unsigned)value;return value;}
inline unsigned SEED_RollLimitedRandomNumber(D2SeedStrc*s,int max){if(max>0){if((max-1)&max)return (unsigned)Roll(s)%max;return Roll(s)&(max-1);}return 0;}
inline unsigned ITEMS_RollLimitedRandomNumber(D2SeedStrc*s,int max){return SEED_RollLimitedRandomNumber(s,max);}
// non-original: named paired frame-state setter exposes both current D2R scalar publications.
inline void SetFrame(D2UnitStrc*u,int frame){u->seqCurrentFrame=frame<<8;u->seqCurrentFrameCopy=frame<<8;}
// 0x00000001403F2040
int sub_00000001403F2040(D2GameStrc*g,D2UnitStrc*u){
 auto rec=sub_00000001400DD730(g->version,ClassId(u));
 if(!rec)return sub_00000001403F17D0(g,u);
 D2_ASSERT(u);
 int frame=u->seqCurrentFrame>>8;
 int size=UnitSizeX(u);int y=GetY(u);int x=GetX(u);
 sub_00000001402AC3F0(UNITS_GetRoom(u),x,y,size,0x40);
 if(frame==rec->subStart-1)SetFrame(u,frame+(int)ITEMS_RollLimitedRandomNumber(&u->seed,rec->subStop-rec->subStart));
 else if(MISSILE_GetCurrentFrame(u)==rec->subStart)SetFrame(u,rec->subStart-3);
 else if(MISSILE_GetCurrentFrame(u)<rec->subStart){frame-=2;if(frame<0)frame=0;SetFrame(u,frame);}
 return sub_00000001403F17D0(g,u);
}

