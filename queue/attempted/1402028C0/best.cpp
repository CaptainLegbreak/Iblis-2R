// Fullprimary Unknown_004F1430.cpp626 SKILLS_CltCreateMissileBurst old004F3290; exactmatched202B10 caller proves8moderninputs with seed moved into secondslot.
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct MissileData{char gap[0x30];int targetX,targetY;};
struct D2UnitStrc{int type;char gap4[12];MissileData*data;};
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==152,"supported descriptor");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
struct Seed{unsigned low,high;};
inline void InitLowSeed(Seed*s,unsigned value){s->low=value;s->high=666;}
inline unsigned long long Random(Seed*s){unsigned long long v=s->high+0x6AC690C5ull*s->low;s->high=unsigned(v>>32);s->low=unsigned(v);return v;}
// Nonoriginal physical address-return view of actual guarded TargetX/Y setters, preserving each existing null check and the source member access (same as verified121B40).
inline MissileData*Data(D2UnitStrc*u){if(!u)return nullptr;if(u->type!=3)return nullptr;return u->data;}
inline int*TargetWord(D2UnitStrc*u,unsigned offset){auto d=Data(u);if(!d)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(d)+offset);}
inline void SetTargetX(D2UnitStrc*u,int value){auto p=TargetWord(u,0x30);if(p)*p=value;}
inline void SetTargetY(D2UnitStrc*u,int value){auto p=TargetWord(u,0x34);if(p)*p=value;}
// 0x1402028C0
void SKILLS_CltCreateMissileBurst(D2UnitStrc*u,unsigned seed,int x,int y,int skill,int level,int missile,int count){Seed local;InitLowSeed(&local,seed);D2MissileStrc p;memset(&p,0,sizeof p);p.flags=3;p.x=x;p.y=y;p.owner=u;p.missile=missile;p.skill=skill;p.level=level;if(count>0){unsigned long long remaining=unsigned(count);do{p.targetX=unsigned(Random(&local))%40-20;p.targetY=unsigned(Random(&local))%40-20;if(!p.targetX&&!p.targetY)p.targetX=20;auto child=reinterpret_cast<D2UnitStrc*>(sub_00000001401316E0(&p,0));if(child){SetTargetX(child,local.low);SetTargetY(child,((unsigned short)p.targetY<<16)+(unsigned short)p.targetX);}}while(--remaining);}}
