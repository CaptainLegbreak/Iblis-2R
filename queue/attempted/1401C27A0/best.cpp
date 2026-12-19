#include "D2Assert.h"
// Full primary Client GfxUtil/Missile callbacks, validated ClientDo source prefix.
struct Skill {char a[0x14];unsigned flags;char b[0xC];int p1,p2,p3,p4;};
struct Skills {void* first;void* left;void* right;Skill* used;};
struct Object_1402019A0 {unsigned type;int cls,id,mode;void* data;char a18[0x20];void* path;char a40[0xC];unsigned frame,frameCopy,seqSpeed;int currentFrame,frameCount;char a64[0x9C];Skills* skills;char a108[0x24];int owner;char a130[0x8D];unsigned char version;};
using Unit=Object_1402019A0;
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline Skill* Used(Unit*u){D2_ASSERT(u);auto s=u->skills;return s?s->used:nullptr;}
struct Record_1401B7560 {char a[0x140];short missile;char b[0x4E];int calc[2];};
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
// Actual Common Units.cpp1352 setter, modern animation snapshot at50 mirrors the updated frame.
inline void SetFrame(Unit*u,int f){D2_ASSERT(u);unsigned precise=(f<<8)+(u->frame&255);u->frame=precise;u->frameCopy=precise;}
// 0x00000001401C27A0
int GFXUTIL_CltDoSetAnimFrameFromCalc(Unit*u,int id,int level){auto version=Version(u);auto r=sub_000000014006CD90(version,id);if(!r)return 0;auto s=Used(u);if(!s)return 0;if(s->flags&2){s->flags=0;SetFrame(u,sub_00000001402C1610(version,u,r->calc[1],id,level));}else{SetFrame(u,sub_00000001402C1610(version,u,r->calc[0],id,level));}return 1;}





