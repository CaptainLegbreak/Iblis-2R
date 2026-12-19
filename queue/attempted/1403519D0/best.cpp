#include "D2Assert.h"
struct D2UnitStrc{int type,classId,id,mode;char pad[0xA2];unsigned short skill;char pad2[4];D2UnitStrc* owner;char pad3[0x64];unsigned dwFlagEx;};
void sub_00000001402AA2B0(D2UnitStrc*); // 0x1402AA2B0
#include <cstring>
#include <intrin.h>
// 0x1403519D0
int sub_00000001403519D0(void*,D2UnitStrc* unit,const void* input,int length){D2_ASSERT(length==3);unsigned char packet[3];memcpy(packet,input,3);
// non-original: compiler boundary retains the observed local three-byte packet copy.
_ReadWriteBarrier();unsigned short skill=*reinterpret_cast<unsigned short*>(packet+1);if(skill<26||skill>39)return 1;D2_ASSERT(unit);if(unit->dwFlagEx&0x400)return 1;unit->skill=skill;unit->owner=nullptr;sub_00000001402AA2B0(unit);unit->dwFlagEx|=0x400;return 0;}
