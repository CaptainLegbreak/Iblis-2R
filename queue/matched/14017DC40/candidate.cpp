#include "D2Assert.h"
struct PointU_140244D00{unsigned x,y;};struct PointI_140244D00{int x,y;};struct Path{PointU_140244D00 point;};
struct Skill{char a[0x20];int counter,p1;};struct SkillList{char a[0x18];Skill*used;};
struct D2UnitStrc{int type,cls,id,mode;void*data;char a18[0x10];unsigned seedLow,seedHigh;char a30[8];Path*path;char a40[0xC];unsigned frame,frameCopy,seqSpeed;int counter,current,previous,frameCount;char a68[0x98];SkillList*skills;char a108[0x1C];unsigned flags;int a128,owner;char a130[0x8D];unsigned char version;};
struct Record_1401B7560{char a[0x31];unsigned char monAnim;char a32[0x52];int auraRange;char a88[0xB8];short missileA,missileB;char a144[0x28];int clientCalc;};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x0000000140067390
struct Object_1401B5340;
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x000000014028D240
// Not in the original source: noalias, for the callee below. It tells the compiler what the link knew from its body.
__declspec(noalias) int sub_0000000140180A70(D2UnitStrc*,int*,int*); // 0x0000000140180A70
// iblis: differs same actual Unit prefix as canonical target-coordinate helper.
struct Tables{char a[0x1128];int missileCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline int Owner(D2UnitStrc*u){if(!u)return -1;return u->owner;}
inline Skill*Used(D2UnitStrc*u){D2_ASSERT(u);auto s=u->skills;if(!s)return nullptr;return s->used;}
// Minimal exact intrinsic ABI declarations from pinned MSVC14.28 xmmintrin/emmintrin headers.
// The full header additionally imports unused allocation helpers requiring absent malloc.h; no tool/settings/flags changed.
void sub_0000000140244D00(PointU_140244D00,PointU_140244D00,PointI_140244D00*,unsigned*); // 0x0000000140244D00
struct Mover_140225230;
void sub_0000000140225230(Mover_140225230*,float); // 0x0000000140225230
// Complete source-known PATH direction helper shape with actual packed16.16 center conversion and four real inputs.
inline void Direction(D2UnitStrc*u,int x,int y){D2_ASSERT(u);D2_ASSERT(u->type!=5);auto path=u->path;if(path){PointU_140244D00 target={unsigned(x)*65536u+0x8000,unsigned(y)*65536u+0x8000};PointI_140244D00 step;unsigned direction;sub_0000000140244D00(path->point,target,&step,&direction);float value=static_cast<float>(static_cast<unsigned char>(direction));sub_0000000140225230(reinterpret_cast<Mover_140225230*>(path),value);}}
D2UnitStrc*SKILLS_CltCreateSkillMissile(D2UnitStrc*,int,const int*,int,int,int,int,bool,int); // 0x000000014017D3A0
// Complete primary UnknownDF4B0748 role; current9-slot API independently corroborated by both Pair and Charged fullcallers: unit,missile,velocityTable,x,y,id,level,actual byte8,counter20. Opaque unchanged, no clobber assertion.
extern const int gaMissileVelocityCharged[5] = {-1,-3,-2,-1,0}; // 0x0000000141633630
struct Linked_140067150{char a[0x109];unsigned char inferno;};
Linked_140067150*sub_0000000140067150(unsigned char,int); // 0x0000000140067150
inline void SetInfernoFrames(Record_1401B7560*row,D2UnitStrc*u){if(u&&u->type==1){auto mon=sub_0000000140067150(Version(u),u->cls);if(mon){if(row->monAnim==14){u->frame=(unsigned(mon->inferno)<<8)+(u->frame&255)-256u;u->frameCopy=u->frame;u->frameCount=(int(mon->inferno)+1)*256;}else{u->current=unsigned(mon->inferno-1)<<8;u->previous=u->current;}}return;}D2_ASSERT(u);u->frame=(8<<8)+(u->frame&255);u->frameCopy=u->frame;u->frameCount=0x500;}
// Full primary UnknownDF4B0940 SetInfernoFrames; current monotxt2 byte109/skillMonAnim31, mirrored animation fields. Unsigned DWORD frame arithmetic expresses defined physical wrap for inferno0, no negative signed-left-shift assumption.
// Full primary UnknownDF4B0823, current postincrement compares OLD counter toMax (rather than classic newcounter), actualcounter20 forwarded.
// 0x000000014017DC40
int SKILLS_CltDoChargedMissile(D2UnitStrc*u,int id,int level){auto v=Version(u);auto row=sub_0000000140067390(v,id);if(!row)return 0;const int missile=row->missileA;if(missile<0||missile>=GetTables(v)->missileCount)return 0;auto skill=Used(u);if(!skill)return 0;int maximum = row->clientCalc;
    maximum = sub_000000014028D240(v,reinterpret_cast<Object_1401B5340*>(u),maximum,id,level);int old=skill->p1;skill->p1=old+1;if(old<maximum)return 0;skill->p1=0;int x,y;if(!sub_0000000140180A70(u,&x,&y))return 0;const int targetY=y;Direction(u,x,targetY);SKILLS_CltCreateSkillMissile(u,missile,gaMissileVelocityCharged,x,targetY,id,level,true,skill->counter);++skill->counter;SetInfernoFrames(row,u);return 1;}
