#include "D2Assert.h"
// Non-original animation-state prefix and explicit signed64 float conversion inferred from CVTTSS2SI R8/R9.
struct Unit{char p[0x40];void* animation;int maximum,frame,previous,rate,unused58,alternate,alternatePrevious,remaining;short alternateRate;unsigned char sequence;char p6b[0xb9];unsigned flags,flagsEx;};
int sub_00000001402386A0(Unit*,int); // 0x00000001402386A0
int sub_000000014023BA90(Unit*); // 0x000000014023BA90
// 0x0000000140238A60
void sub_0000000140238A60(Unit* unit,float elapsed){D2_ASSERT(unit);unit->sequence=0;if(unit->animation){unit->flags&=~0x4000U;int old=unit->frame;unit->previous=old;auto step=(long long)((float)unit->rate*elapsed);unit->frame=old+(int)step;if(unit->frame>=unit->maximum)unit->frame%=unit->maximum;unit->remaining-=(int)step;if(sub_00000001402386A0(unit,old))unit->flags|=0x4000;if(unit->remaining>0)unit->flagsEx&=~0x8000000U;else unit->flagsEx|=0x8000000U;}else{int old=unit->alternate;int rate=unit->alternateRate;unit->alternatePrevious=old;auto step=(long long)((float)rate*elapsed);int current=old+(int)step;unit->alternate=current;if(current+rate<unit->remaining)unit->flagsEx&=~0x8000000U;else unit->flagsEx|=0x8000000U;if(current>=unit->remaining&&unit->remaining){int base=sub_000000014023BA90(unit);unit->alternate=unit->alternate%unit->remaining+(base<<8);}}}
