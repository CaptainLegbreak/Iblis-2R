// iblis: std:c++17
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <algorithm>
#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct D2UnitStrc{int dwUnitType;unsigned dwClassId;char prePath[0x30];void* path;char pad[0x138];int cachedType;unsigned cachedKind;int width,height;};
inline int X(D2UnitStrc* unit){switch(unit->dwUnitType){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x10);default:if(unit->path)return *(unsigned short*)((char*)unit->path+2);return 0;}}
inline int Y(D2UnitStrc* unit){switch(unit->dwUnitType){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x14);default:if(unit->path)return *(unsigned short*)((char*)unit->path+6);return 0;}}
inline int ApplyRatio_293A70(int value,int multiplier,int divisor){if(!divisor)return 0;if(value>0x100000){if(divisor>(value>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)multiplier*(unsigned int)(value/divisor));}if(multiplier>0x10000){if(divisor>(multiplier>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)value*(unsigned int)(multiplier/divisor));}return (int)((unsigned int)multiplier*(unsigned int)value)/divisor;}

int sub_0000000140413240(D2UnitStrc*,int,int); // 0x0000000140413240
// 0x0000000140415BD0
int sub_0000000140415BD0(D2UnitStrc* unit,D2UnitStrc* target,int radius){if(!radius)return 100;int y=Y(target);int x=X(target);unsigned distance=sub_0000000140413240(unit,x,y);unsigned limited=distance>(unsigned)radius?(unsigned)radius:distance;int percent=ApplyRatio_293A70(radius-limited,100,radius);const int& bound=100;int value;if(percent<0)value=0;else{percent=std::min(percent,bound); { void* q_; if (unit) q_ = 0; else q_ = (void*)(unit); if (q_) { _ReadWriteBarrier(); } }value=100*percent/(295-2*percent);}
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    { void* pNone; if (percent) pNone = 0; else pNone = (void*)(percent); if (pNone) { _ReadWriteBarrier(); } }
int result=0;if(value>=0)result=std::min(value,bound);return result;}
