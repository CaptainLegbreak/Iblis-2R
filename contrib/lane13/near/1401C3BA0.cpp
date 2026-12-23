#include "D2Assert.h"
struct PointU_14028BD30{unsigned x,y;};struct PointI_14028BD30{int x,y;};struct Path{PointU_14028BD30 point;};
struct Skill{char a[0x20];int counter,p1;};struct SkillList{char a[0x18];Skill*used;};
struct D2UnitStrc{int type,cls,id,mode;void*data;char a18[0x10];unsigned seedLow,seedHigh;char a30[8];Path*path;char a40[0xC];unsigned frame,frameCopy,seqSpeed;int counter,current,previous,frameCount;char a68[0x98];SkillList*skills;char a108[0x1C];unsigned flags;int a128,owner;char a130[0x8D];unsigned char version;};
struct Record_1401B7560{char a[0x31];unsigned char monAnim;char a32[0x52];int auraRange;char a88[0xB8];short missileA,missileB;char a144[0x28];int clientCalc;};
__declspec(noalias) Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
struct Object_1402019A0;
__declspec(noalias) int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
__declspec(noalias) int sub_00000001401B7730(D2UnitStrc*,int*,int*); // 0x00000001401B7730
// iblis: differs same actual Unit prefix as canonical target-coordinate helper.
struct Tables{char a[0x1160];int missileCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline int Owner(D2UnitStrc*u){if(!u)return -1;return u->owner;}
inline Skill*Used(D2UnitStrc*u){D2_ASSERT(u);auto s=u->skills;if(!s)return nullptr;return s->used;}
// Minimal exact intrinsic ABI declarations from pinned MSVC14.28 xmmintrin/emmintrin headers.
// The full header additionally imports unused allocation helpers requiring absent malloc.h; no tool/settings/flags changed.
typedef union __declspec(intrin_type) __declspec(align(16)) __m128 {float m128_f32[4];unsigned __int64 m128_u64[2];__int8 m128_i8[16];__int16 m128_i16[8];__int32 m128_i32[4];__int64 m128_i64[2];unsigned __int8 m128_u8[16];unsigned __int16 m128_u16[8];unsigned __int32 m128_u32[4];} __m128;
typedef union __declspec(intrin_type) __declspec(align(16)) __m128i {__int8 m128i_i8[16];__int16 m128i_i16[8];__int32 m128i_i32[4];__int64 m128i_i64[2];unsigned __int8 m128i_u8[16];unsigned __int16 m128i_u16[8];unsigned __int32 m128i_u32[4];unsigned __int64 m128i_u64[2];} __m128i;
extern "C" __m128 _mm_cvtepi32_ps(__m128i);
extern "C" __m128i _mm_cvtsi32_si128(int);
extern "C" float _mm_cvtss_f32(__m128);
#pragma intrinsic(_mm_cvtepi32_ps,_mm_cvtsi32_si128,_mm_cvtss_f32)
__declspec(noalias) void sub_000000014028BD30(PointU_14028BD30,PointU_14028BD30,PointI_14028BD30*,unsigned*); // 0x000000014028BD30
struct Mover_14026C0B0;
__declspec(noalias) void sub_000000014026C0B0(Mover_14026C0B0*,float); // 0x000000014026C0B0
// Complete source-known PATH direction helper shape with actual packed16.16 center conversion and four real inputs.
inline void Direction(D2UnitStrc*u,int x,int y){D2_ASSERT(u);D2_ASSERT(u->type!=5);auto path=u->path;if(path){PointU_14028BD30 target={unsigned(x)*65536u+0x8000,unsigned(y)*65536u+0x8000};PointI_14028BD30 step;unsigned direction;sub_000000014028BD30(path->point,target,&step,&direction);sub_000000014026C0B0(reinterpret_cast<Mover_14026C0B0*>(path),_mm_cvtss_f32(_mm_cvtepi32_ps(_mm_cvtsi32_si128(static_cast<unsigned char>(direction)))));}}
// non-original whole-vector conversion of the same actual byte direction into the scalar lowfloat ABI; upper lanes zero as native, no extra arithmetic/value uses.
__declspec(noalias) D2UnitStrc*SKILLS_CltCreateSkillMissile(D2UnitStrc*,int,const int*,int,int,int,int,bool,int); // 0x00000001401C3300
// Complete primary UnknownDF4B0748 role; current9-slot API independently corroborated by both Pair and Charged fullcallers: unit,missile,velocityTable,x,y,id,level,actual byte8,counter20. Opaque unchanged, no clobber assertion.
extern const int gaMissileVelocityCharged[5] = {-1,-3,-2,-1,0}; // 0x000000014171F920
struct Linked_14006CB50{char a[0x109];unsigned char inferno;};
__declspec(noalias) Linked_14006CB50*sub_000000014006CB50(unsigned char,int); // 0x000000014006CB50
inline void SetInfernoFrames(Record_1401B7560*row,D2UnitStrc*u){if(u&&u->type==1){auto mon=sub_000000014006CB50(Version(u),u->cls);if(mon){if(row->monAnim==14){u->frame=(unsigned(mon->inferno)<<8)+(u->frame&255)-256u;u->frameCopy=u->frame;u->frameCount=(int(mon->inferno)+1)*256;}else{u->current=(int(mon->inferno)-1)*256;u->previous=u->current;}}return;}D2_ASSERT(u);u->frame=(8<<8)+(u->frame&255);u->frameCopy=u->frame;u->frameCount=0x500;}
// Full primary UnknownDF4B0940 SetInfernoFrames; current monotxt2 byte109/skillMonAnim31, mirrored animation fields. Unsigned DWORD frame arithmetic expresses defined physical wrap for inferno0, no negative signed-left-shift assumption.
// Full primary UnknownDF4B0823, current postincrement compares OLD counter toMax (rather than classic newcounter), actualcounter20 forwarded.
// 0x00000001401C3BA0
int SKILLS_CltDoChargedMissile(D2UnitStrc*u,int id,int level){auto v=Version(u);auto row=sub_000000014006CD90(v,id);if(!row)return 0;const int missile=row->missileA;if(missile<0||missile>=GetTables(v)->missileCount)return 0;auto skill=Used(u);if(!skill)return 0;int maximum=sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),row->clientCalc,id,level);int old=skill->p1;skill->p1=old+1;if(old<maximum)return 0;skill->p1=0;int x,y;if(!sub_00000001401B7730(u,&x,&y))return 0;const int targetY=y;Direction(u,x,targetY);SKILLS_CltCreateSkillMissile(u,missile,gaMissileVelocityCharged,x,targetY,id,level,true,skill->counter);++skill->counter;SetInfernoFrames(row,u);return 1;}


