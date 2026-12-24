#include "D2Assert.h"
struct Seed{unsigned low,high;};struct D2UnitStrc{char prefix[0x28];Seed seed;};
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"verified actual descriptor");
void*sub_0000000140110210(D2MissileStrc*,int); // 0x140110210
__forceinline unsigned Random(Seed*seed){const unsigned long long next=static_cast<unsigned long long>(seed->high)+static_cast<unsigned long long>(seed->low)*0x6AC690C5u;seed->high=static_cast<unsigned>(next>>32);seed->low=static_cast<unsigned>(next);return static_cast<unsigned>(next);}
__forceinline unsigned Limited(Seed*seed,int max){if(max<=0)return 0;if((max-1)&max)return Random(seed)%max;return Random(seed)&(max-1);}
// Full primary Skills.cpp2108 SpawnMissileRing plus exact public seed helpers2080; ordinary deterministic game RNG, not cryptography.
// Actual current initializer70=8 replaces classic function pointer; two current output range pointer slots preserve every result until capacity. Local version delta, no downstream body work.
// 0x140184AE0
void sub_0000000140184AE0(D2UnitStrc*u,D2MissileStrc*p,int range,int count,D2UnitStrc**out,D2UnitStrc**end){D2_ASSERT(u);int direction=Random(&u->seed)&3;const int x=p->x,y=p->y;for(int i=0;i<count;++i){int ox,oy;switch(direction){case 0:ox=-16;oy=-16;break;case 1:ox=-16;oy=16;break;case 2:ox=16;oy=16;break;case 3:ox=16;oy=-16;break;default:ox=0;oy=0;break;}direction=(direction+1)%4;p->x=Limited(&u->seed,2*range)-range+x;p->y=Limited(&u->seed,2*range)-range+y;p->targetX=p->x+ox;p->targetY=p->y+oy;p->initializer=8;p->initArg=direction<<4;auto missile=reinterpret_cast<D2UnitStrc*>(sub_0000000140110210(p,0));if(out!=end)*out++=missile;}}
