#include "D2Assert.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Non-original compiler boundary keeps the two full flag-value decisions distinct.
struct ItemData{char pad[0x18];unsigned flags;};
struct D2UnitStrc{int dwUnitType;unsigned dwClassId;char pad8[8];ItemData*data;char pad18[0x1a5];unsigned char tableIndex;};
struct Record_14026DAD0{char pad[8];unsigned char allowed;char pad9[7];unsigned char useColor;};
struct Record_14025BCE0{char pad[0x12e];short type;char pad130[0x12];unsigned char color;};
Record_14026DAD0* sub_000000014026DAD0(unsigned,int); // 0x000000014026DAD0
// iblis: differs non-original full-width caller view of version register; inputs remain byte-valued, retaining the observed full ECX zero initialization.
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0

int sub_000000014026E130(D2UnitStrc*); // 0x000000014026E130
struct Unit;
int sub_0000000140272840(Unit*); // 0x0000000140272840
int sub_0000000140275FF0(D2UnitStrc*,int*); // 0x0000000140275FF0
inline int Type(D2UnitStrc* u){if(u->dwUnitType!=4)return 0;auto record=sub_000000014025BCE0(u->tableIndex,u->dwClassId);int type=-1;if(record)type=record->type;return type;}
// Non-original full-value comparison boundary prevents combining independent flag predicates.
extern "C" int memcmp(const void*,const void*,unsigned long long);
inline unsigned long long Flag(unsigned flags,unsigned mask){return flags&mask;}
// 0x000000014026E220
int sub_000000014026E220(D2UnitStrc* u){if(!u||u->dwUnitType!=4||!u->data)return 0;auto flags=u->data->flags;if(!Flag(flags,0x10))return 0;_ReadWriteBarrier();if(Flag(flags,0x400000))return 0;int result;if(sub_0000000140275FF0(u,&result)&&!result)return 1;auto record=sub_000000014026DAD0(u->tableIndex,Type(u));if(!record||!record->allowed)return 0;if(sub_000000014026E130(u))return 1;if(sub_0000000140272840((Unit*)u))return 1;return 0;}
