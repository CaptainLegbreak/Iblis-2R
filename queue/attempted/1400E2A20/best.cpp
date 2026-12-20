// iblis: std:c++17
#include "D2Assert.h"
struct Gfx{unsigned char entries[20][2];};
struct D2UnitStrc{unsigned type;unsigned cls;unsigned id;int mode;char a10[0x30];void*sequence;char a48[0x10];int sequenceMode;char a5c[0x1C];Gfx*gfx;};
void* LoadPlayer(D2UnitStrc*,int); // 0x00000001400DF2A0
void LoadMonster(D2UnitStrc*,int); // 0x00000001400DF620
void LoadObject(D2UnitStrc*,int); // 0x00000001400DF760
void ConvertMode(D2UnitStrc*,unsigned*,unsigned*,int*); // 0x0000000140293F90
inline void* AnimSeq(D2UnitStrc*u){if(!u)return nullptr;if(u->type==0||u->type==1)return u->sequence;return nullptr;}
inline int AnimMode(D2UnitStrc*u){if(!u)return 0;if(AnimSeq(u))return u->sequenceMode;return u->mode;}
inline void SetGfxByte(D2UnitStrc*u,unsigned index){auto gfx=u?u->gfx:nullptr;if(gfx)gfx->entries[index][0]=1;}
// Full primary Client/ENGINE/Gfx.cpp3505 RefreshUnitGfx, Units.cpp1285 and GfxUtil.cpp1570.
// Exact1CDAE0 caller identifies refresh role. Modern player loader returns layer instead of classic output pointer; retained as opaque API. Monster/object dispatch roles follow the same source switch.
// 0x00000001400E2A20
void sub_00000001400E2A20(D2UnitStrc*u,int unused){unsigned type;unsigned cls;if(u){type=u->type;cls=u->cls;}else{type=6;cls=-1;}int mode=AnimMode(u);ConvertMode(u,&type,&cls,&mode);switch(type){case 0:if(LoadPlayer(u,mode))SetGfxByte(u,mode);return;case 1:LoadMonster(u,mode);return;case 2:LoadObject(u,mode);return;default:D2_ASSERT(false);return;}}

