#include "D2Assert.h"
struct Unit2D69D0{unsigned type;int classId;int id,mode;char p10[0x30];void* animation;char p48[0x10];int storedMode;};
void sub_000000014024CFD0(Unit2D69D0*,int*,int*,int*); // 0x000000014024CFD0
int sub_000000014028E6A0(Unit2D69D0*,int,int,int,void*,void*,void*,void*,int,int,unsigned char); // 0x000000014028E6A0
// Non-original live unit prefix and observed nine-input ABI. Incoming slots5/6 are overwritten by local normalized mode/type before any read.
// 0x000000014028ECF0
int sub_000000014028ECF0(Unit2D69D0* unit,void* a,void* b,void* c,int mode,int type,void* context,int overrideMode,unsigned char flag){D2_ASSERT(unit);type=unit->type;int classId=unit->classId;if(unit->type<=1 && unit->animation)mode=unit->storedMode;else mode=unit->mode;sub_000000014024CFD0(unit,&type,&classId,&mode);return sub_000000014028E6A0(unit,classId,overrideMode==-1?mode:overrideMode,type,context,a,b,c,1,1,flag);}
