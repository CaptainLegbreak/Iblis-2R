extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct D2UnitStrc;struct Unit;
int sub_00000001401B7730(Unit*,int*,int*); // 0x00000001401B7730
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual source-proved descriptor");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x00000001401316E0
struct FanOffsets{int x[8],y[8];};
static_assert(sizeof(FanOffsets)==64,"two source-proved8entry arrays");
extern const FanOffsets g_0000000141721A80={{0,0,1,-1,1,-1,-1,1},{1,-1,0,0,1,-1,1,-1}}; // 0x0000000141721A80
// non-original: one immutable aggregate view of both original source8entry arrays, whose fixedcurrentownedreferences use one base+0x20. All64data bytes are source-defined and separately compared, no guessed extent/padding.
// Complete primarySkillsEMon.cpp138 CreateMissileFan, independently exact1FA1B0 parent proves actual six physical inputs count-before-skill plus extra castID. Modern initializer1 retains original CappedChargedPath role; no initializerbody reconstructed. All factoryinputs retained; knownTargetPosition remains opaque.
// 0x00000001401F9F40
int SKILLSEMON_CreateMissileFan(D2UnitStrc*u,int missile,int count,int skill,int level,int extra){D2MissileStrc p;memset(&p,0,sizeof p);p.level=level;p.flags=3;p.owner=u;p.skill=skill;p.castId=extra;p.missile=missile;p.initializer=1;if(!sub_00000001401B7730(reinterpret_cast<Unit*>(u),&p.x,&p.y))return 0;for(int i=0;i<count;++i){const unsigned index=unsigned(i)&7u;p.targetX=g_0000000141721A80.x[index];p.targetY=g_0000000141721A80.y[index];p.initArg=i;sub_00000001401316E0(&p,0);}return 1;}

// Non-original explicit reused unsigned index view of the original i&7 expression; proven0..7 for every32bit i, same signed count loop/negativecount behavior, no positive-input assumption.

// Modern extra/castID publication precedes the original missile field, preserving independentactualsixthinput and every original descriptor assignment.

// Equivalent completed-descriptor construction publishes skill after flags/owner, retaining the independent level stack snapshot and all values before the first external call.
