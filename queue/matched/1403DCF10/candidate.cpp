#include "D2Assert.h"
// non-original: private linkage of the complete verified Fog leaf exposes its actual preserved registers. The retail assert still calls this real noinline helper; it is not replaced by a caller intrinsic.
extern "C" void*_ReturnAddress();
#pragma intrinsic(_ReturnAddress)
namespace Fog_339{static __declspec(noinline) const char*FOG_GetReturnAddress();}
// 0x000000014074FF70
const char*Fog_339::FOG_GetReturnAddress(){return (const char*)_ReturnAddress();}
#define FOG_GetReturnAddress() Fog_339::FOG_GetReturnAddress()

struct MonsterData3D9690{char p[0x1A];unsigned short flags;};
struct Unit3D9690{int type;char p[0xC];MonsterData3D9690* data;char p2[0x10];unsigned seed,high;};
struct Choice3D9690{int a,b,c;};
extern Choice3D9690 g_0000000141647280[5]; // 0x0000000141647280
void sub_00000001403DADD0(void*,Unit3D9690*,int,int,int); // 0x00000001403DADD0
// Non-original partial monster/seed/table views, preserving the ordinary multiply-with-carry RNG.
// 0x00000001403DCF10
void sub_00000001403DCF10(void* game,Unit3D9690* unit,int unused,int force){if(unit&&unit->type==1){if(!force&&unit->data&&(unit->data->flags&0x410))return;}else {if(!force)return;D2_ASSERT(unit);}unsigned long long value=(unsigned long long)unit->seed*0x6AC690C5+unit->high;unit->seed=(unsigned)value;unit->high=(unsigned)(value>>32);auto& choice=g_0000000141647280[(int)((unsigned)value%5)];sub_00000001403DADD0(game,unit,choice.a,choice.b,choice.c);}
